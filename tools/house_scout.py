"""Read an Astrafora Housebook and locate storefronts for an art study. No writes."""
import argparse
import csv
import json
import math
from pathlib import Path


TRADES = {
    "蜂蜜パンの店": "Honey and wheat", "ミルの喫茶店": "Miru - white cat",
    "生活鍛冶の店": "Hearth and anvil", "商工会の窓口": "Merchants balance",
    "煮込み食堂": "Supper bowl", "製本屋": "Park bindery", "薬草店": "Mortar and vial",
    "花屋": "Petals", "天球儀の工房": "Starlight instruments", "住宅": "Home",
}
NAMES = {v: k for k, v in TRADES.items()}
FIELDS = "x z y front_x front_z width height depth traffic care age".split()


def read_book(path):
    with path.open(encoding="utf-8-sig", newline="") as f:
        reader = csv.DictReader(f)
        missing = set(FIELDS + ["trade", "featured", "quay"]) - set(reader.fieldnames or ())
        if missing:
            raise ValueError("台帳の列が不足 " + ", ".join(sorted(missing)))
        seen = set()
        for row in reader:
            data = {k: float(row[k]) for k in FIELDS}
            key = data["x"], data["z"]
            if key in seen:
                raise ValueError(f"正面位置の重複 {key}。対象を原本で確認してください")
            seen.add(key)
            if (not all(map(math.isfinite, data.values())) or not row["trade"]
                    or any(not 0 <= data[k] <= 1 for k in ("traffic", "care", "age"))
                    or row["featured"] not in ("0", "1") or int(row["quay"]) < 0):
                raise ValueError(f"{reader.line_num} 行目の値を確認してください")
            yield dict(data, trade=row["trade"], featured=int(row["featured"]), quay=int(row["quay"]))
        if not seen:
            raise ValueError("台帳に建物がありません")


def bridge_frame(path):
    """Inverse of source/survey.py's local(). The world origin is not the footbridge."""
    plan = json.loads(path.read_text(encoding="utf-8-sig"))
    points = plan["points"]
    south, north = (points[k] for k in plan["bridges"]["foot"]["ends"])
    de, dn = north[1] - south[1], north[2] - south[2]
    length = math.hypot(de, dn)
    if not math.isfinite(length) or length == 0:
        raise ValueError("橋の両端を確認してください")
    sn, cs = de / length, dn / length
    east, northing = (south[1] + north[1]) / 2, (south[2] + north[2]) / 2

    def world(x, z):
        return east + cs*x + sn*z, northing - sn*x + cs*z

    return points, world


def query(args):
    rows = list(read_book(args.book))
    trade = TRADES.get(args.trade, args.trade)
    if trade and trade not in {r["trade"] for r in rows}:
        raise ValueError("業種を確認してください。候補 " + "、".join(sorted({NAMES.get(r["trade"], r["trade"]) for r in rows})))
    center = args.near
    if args.plan:
        points, world = bridge_frame(args.plan)
        if args.point:
            point = points[args.point]
            center = point[1:3]
            print(f"設計案 {args.point} {point[0]}  東・北 {center[0]}, {center[1]} m")
    if center is not None and (len(center) != 2 or not all(map(math.isfinite, center))):
        raise ValueError("検索中心の座標を確認してください")
    found = []
    for r in rows:
        if trade and r["trade"] != trade:
            continue
        if (args.featured and not r["featured"]) or (args.quay is not None and r["quay"] != args.quay):
            continue
        local = r["x"], r["z"]
        if args.plan:
            r["east"], r["north"] = world(*local)
        if center is not None:
            pos = (r["east"], r["north"]) if args.point else local
            r["distance"] = math.dist(pos, center)
            if r["distance"] > args.radius:
                continue
        found.append(r)

    found.sort(key=lambda r: (r.get("distance", 0), r["x"], r["z"]))
    total = len(found)
    if args.spread and total:
        found.sort(key=lambda r: r["care"])
        found = [found[i] for i in sorted({0, total // 2, total - 1})]
    elif args.limit:
        found = found[:args.limit]
    print(f"{args.book}  全{len(rows)}軒中 {total}軒該当  {len(found)}軒表示")
    if not found:
        print("条件内の台帳登録は0軒です。台帳外の個別建築や簡略建物も確認してください。")
        return
    for r in found:
        name = NAMES.get(r["trade"], r["trade"])
        tag = " 主店舗" if r["featured"] else (f" 河岸{r['quay']}" if r["quay"] else "")
        loc = f"  平面距離 {r['distance']:.1f}m" if center is not None else ""
        if args.plan:
            loc += f"  設計案の東・北 {r['east']:.2f}, {r['north']:.2f}m"
        print(f"{name}{tag}  XZ {r['x']:.3f}, {r['z']:.3f}m  Y {r['y']:.3f}m{loc}")
        print(f"  正面XZ ({r['front_x']:.3f}, {r['front_z']:.3f})  幅×高さ×奥行 "
              f"{r['width']:.2f}×{r['height']:.2f}×{r['depth']:.2f}m  "
              f"出入り {r['traffic']:.4f}  手入れ {r['care']:.4f}  下地 {r['age']:.4f}")


def main():
    p = argparse.ArgumentParser(description="アストラフォラの建物台帳を読み、比較候補を表示します。距離は正面位置間の水平距離です。")
    p.add_argument("book", type=Path, help="対象版の Housebook.csv")
    p.add_argument("--trade", help="台帳の業種名、または " + "、".join(TRADES))
    role = p.add_mutually_exclusive_group()
    role.add_argument("--featured", action="store_true", help="主店舗のみ")
    role.add_argument("--quay", type=int, help="運河沿いの住宅番号（1から）")
    p.add_argument("--plan", type=Path, help="台帳と対応する座標.json。設計案の東・北も表示")
    area = p.add_mutually_exclusive_group()
    area.add_argument("--point", help="設計案の地点キー。--plan と併用")
    area.add_argument("--near", nargs=2, type=float, metavar=("X", "Z"), help="台帳の局所座標")
    p.add_argument("--radius", type=float, help="--near または --point からの半径 m")
    pick = p.add_mutually_exclusive_group()
    pick.add_argument("--spread", action="store_true", help="手入れ順の先頭・中央・末尾、最大3軒")
    pick.add_argument("--limit", type=int, help="表示数を制限")
    a = p.parse_args()
    if a.point and not a.plan:
        p.error("--point には --plan が必要です")
    if bool(a.near or a.point) != (a.radius is not None):
        p.error("--near または --point と --radius を併用してください")
    if a.radius is not None and (a.radius < 0 or not math.isfinite(a.radius)):
        p.error("半径は0以上の有限値です")
    if any(n is not None and n < 1 for n in (a.limit, a.quay)):
        p.error("表示数と河岸番号は1以上です")
    try:
        query(a)
    except (OSError, ValueError, TypeError, KeyError, IndexError, csv.Error) as e:
        p.error(f"台帳・座標・検索条件を確認してください  {e}")


if __name__ == "__main__":
    main()
