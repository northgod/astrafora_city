"""Check the ecology register and refresh its two offline entry points."""
import argparse
import json
import re
import buildings
from functools import lru_cache
from pathlib import Path

HERE = Path(__file__).resolve().parent
CITY = HERE.parent


def require(value, message):
    if not value:
        raise ValueError(message)


def unique(items):
    result = {}
    for key, value in items:
        require(key not in result, f"Duplicate key: {key}")
        result[key] = value
    return result


def rows(items):
    return unique((item["id"], item) for item in items)


def resolve(base, name):
    path = (base / name).resolve()
    require(path.is_relative_to(base) and path.is_file(), f"Missing file: {name}")
    require(path.relative_to(CITY).parts[0] not in ("tmp", "archive"), name)
    return path


@lru_cache(None)
def read(path):
    return path.read_text(encoding="utf-8")


def check(db):
    entries, zones = rows(db["entries"]), rows(db["zones"])
    sites, groups = db["sites"], db["groups"]
    require(not set(zones).intersection(sites), "A site conflicts with a zone")
    for key in [*entries, *groups, *sites, *zones]:
        require(re.fullmatch(r"[a-zA-Z][a-zA-Z0-9_-]*", key), key)
    for site, zone in db["waterSites"].items():
        require(site in sites and zone in zones and site != "library", site)
    used = set()
    for key, e in entries.items():
        require(e["group"] in groups and e["name"] and e["mark"], key)
        require(set(e.get("related", [])) <= entries.keys() - {key}, key)
        if "texture" in e:
            t = e["texture"]
            require(e.get("latin") and e.get("url") and e.get("ref"), key)
            require(all(t.get(k) for k in ("habitat","avoid","scale","dry","wet","near","far")), key)
            require(len(t["palette"]) == 3 and all(re.fullmatch("[A-F0-9]{6}", c) for c in t["palette"]), key)
        require(not e.get("url") or e["url"].startswith("https://"), key)
        require(not set(e.get("season", "")) - set("春夏秋冬"), key)
        require(e["records"] or e.get("byZone"), f"No records for {key}")
        for zone, mark in e.get("byZone", {}).items():
            require(zone in zones and mark in db["keys"] and mark != "—", key)
        for r in e["records"]:
            require(r["site"] in sites and r["state"] in db["states"] and r["note"], key)
            require((r["site"] == "library") == (r["state"] == "素材"), key)
            require(r["refs"] or r["state"] == "分布案", f"No source for {key}")
            used.update(r["refs"])
    require(used == set(db["sources"]), f"Unresolved or unused sources: {used ^ set(db['sources'])}")
    for season in db["calendar"]:
        require(season["site"] in sites and set(season["ids"]) <= entries.keys(), season["title"])
    for volume in db["readings"]:
        book = read(resolve(HERE, volume["path"]))
        payload = book.split('id="ledger" type="application/json">', 1)[1].split("</script>", 1)[0]
        original = rows(json.loads(payload)["entries"])
        for key in volume["ids"]:
            require(key in entries and key in original, f"Missing reading: {key}")
    links = {}
    for key, (caption, name, *anchor) in db["sources"].items():
        src = resolve(CITY, name)
        line = None
        if anchor:
            body = read(src)
            require(len(anchor) == 1 and body.count(anchor[0]) == 1, f"Source changed: {key} in {name}")
            line = body.count("\n", 0, body.index(anchor[0])) + 1
        links[key] = dict(caption=caption, path=name, line=line)
    return links


def table(db):
    out = ["| 分類 | 項目 |", "|---|---|"]
    for key, (_, name) in db["groups"].items():
        items = [f"[{e['name']}](index.html#id={e['id']})" for e in db["entries"] if e["group"] == key]
        out.append(f"| [{name}](index.html#group={key}) | {'、'.join(items) or '未記録'} |")
    return "\n".join(out)


def replace(text, start, end, body):
    require(text.count(start) == 1 and text.count(end) == 1 and text.index(start) < text.index(end), start)
    return text.split(start)[0] + start + "\n" + body + "\n" + end + text.split(end)[1]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument("--update", action="store_true")
    mode.add_argument("--check", action="store_true")
    args = parser.parse_args()
    master = HERE / "分布台帳.json"
    places = HERE / "建築周辺.json"
    db = json.loads(read(master), object_pairs_hook=unique)
    town = buildings.assemble(db, json.loads(read(places), object_pairs_hook=unique))
    links = check(db)
    db["buildings"] = {k:v["name"] for k,v in town["places"].items()}
    data = json.dumps({**db, "sources": links}, ensure_ascii=False, separators=(",", ":")).replace("<", r"\u003c")
    built = json.dumps(town, ensure_ascii=False, separators=(",", ":")).replace("<", r"\u003c")
    md, html = HERE / "README.md", HERE / "index.html"
    survey = HERE / "buildings.html"
    pages = {
        md: replace(read(md), "<!-- groups -->", "<!-- /groups -->", table(db)),
        html: replace(read(html), '<script id="catalog" type="application/json">', '</script><!-- catalog -->', data),
        survey: replace(read(survey), '<script id="town" type="application/json">', '</script><!-- town -->', built),
    }
    for path, new in pages.items():
        if new == read(path):
            continue
        require(args.update, f"Run --update to refresh {path.name}")
        require(path.read_text(encoding="utf-8") == read(path) and
                all(p.read_text(encoding="utf-8") == read(p) for p in (master,places)), "Concurrent edit")
        path.write_bytes(new.encode("utf-8"))
    print(f"{len(db['entries'])} entries, {len(db['groups'])} groups, {len(links)} sources OK")
    print(f"{len(town['places'])} location notes, {len(town['rows'])} survey records OK")


if __name__ == "__main__":
    main()
