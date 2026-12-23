"""Run with python -B tools/test_janitor_classifier.py. All fixtures live in memory."""
from __future__ import annotations

import hashlib
import io
import json
from pathlib import Path
import stat
from types import SimpleNamespace
import unittest
from unittest.mock import patch

if __package__:
    from . import janitor_classifier as city
else:
    import janitor_classifier as city


def sha(data):
    return hashlib.sha256(data).hexdigest()


IMAGE = b"test image"
DIGEST = sha(IMAGE)
SIZE = len(IMAGE)
COPY = "guide/masters/v001/shot.png"
ROOT = city.ROOT
TMP = ROOT / "tmp"


class GuideTests(unittest.TestCase):
    """Use the real parser and SHA-256 reader but no files from the user's project."""

    def setUp(self):
        self.data = {
            "README.md": b"",
            "tmp/shot.png": IMAGE,
            COPY: IMAGE,
            "guide/masters/study_v046/plates/window.png": IMAGE,
            "guide/library/study_v046/index.html": b"book",
            "guide/site/v001/small/a2.webp": b"thumb",
        }
        self.flags = {}
        self.dom = {
            "v001/masters": [["shot.png", SIZE, DIGEST]],
            "v001/sources": [],
            "v001/books": [["tmp/drawing.pdf", "map.pdf", sha(b"book"), 4]],
            "v001/plates": [["a2", "old", "title", "topic", "v001", DIGEST, sha(b"webp"), 4]],
            "v001/films": [[2, "source", "01", "movie", 2, 0, DIGEST, sha(b"film"), 4]],
            "v001/previews": {"small/a2.webp": sha(b"thumb")},
            "study_v046/files": {
                "city": "v046",
                "originals": [["masters/study_v046/plates/window.png", SIZE, DIGEST]],
                "reader": [["library/study_v046/index.html", 4, sha(b"book")]],
            },
        }
        self.persist_records()
        self.request = dict(interface=city.INTERFACE, capabilities=["duplicate_path"],
                            folder=str(ROOT), tmp=str(TMP), project_key="astrafora_city",
                            project_state="進行中", mode="audit", write_policy="none",
                            release_hold=False, tmp_only=False, targets=[""])
        self.directories = set()
        for name in self.data:
            self.directories.update((ROOT / name).parents)

        def lstat(path):
            rel = path.relative_to(ROOT).as_posix()
            directory = path in self.directories and rel not in self.data
            if not directory and rel not in self.data:
                raise FileNotFoundError(rel)
            fields = dict(st_mode=stat.S_IFDIR if directory else stat.S_IFREG,
                          st_size=0 if directory else len(self.data[rel]),
                          st_nlink=1, st_file_attributes=0, st_mtime_ns=10)
            fields.update(self.flags.get(rel, {}))
            return SimpleNamespace(**fields)

        def read(path, mode="r", **kwargs):
            self.assertIn(mode, ("r", "rb"))
            data = self.data[path.relative_to(ROOT).as_posix()]
            return io.BytesIO(data) if mode == "rb" else io.StringIO(data.decode("utf-8"))

        for p in (patch.object(Path, "lstat", lstat),
                  patch.object(Path, "open", read),
                  patch.object(Path, "iterdir", lambda p: iter([p / "v001", p / "study_v046"])),
                  patch.object(city.os, "walk", return_value=[(ROOT, [], ["README.md"])])):
            p.start()
            self.addCleanup(p.stop)

    def persist_records(self):
        for key, data in self.dom.items():
            self.data["guide/records/" + key + ".json"] = json.dumps(data).encode("utf8")

    def answer(self, name="shot.png", **props):
        entry = dict(path=name, bytes=SIZE, symlink=False, record_ref=False)
        entry.update(props)
        result = city.respond(dict(self.request, items=[entry]))
        self.assertEqual(result["interface"], city.INTERFACE)
        self.assertEqual(len(result["items"]), 1)
        row = result["items"][0]
        self.assertEqual(row["path"], name)
        self.assertTrue(row["reason"])
        if row["action"] == "hold":
            self.assertNotIn("duplicate_path", row)
        return row

    def preview(self, name, **changes):
        self.request.update(mode="plan", unit=city.PREVIEW_UNIT, targets=["daywater_r01", "wind_r02"],
                            tmp_only=True, release_hold=True)
        self.request.update(changes)
        self.directories.update((TMP / name).parents)
        self.data["tmp/" + name] = IMAGE
        return self.answer(name)["action"]

    def test_preview_only_explicit_frames(self):
        self.data["README.md"] = b"tmp/daywater_r01 tmp/daywater_r01/%d.png tmp/daywater_r01/5.png"
        self.assertEqual(self.preview("daywater_r01/1151.png"), "delete")
        for leaf in ("5.png", "1152.png", "01.png", "-1.png", "0.rain", "0.mp4", "0.wav",
                     "0.s16le", "poster.png", "1_b.png", "sub/1.png"):
            self.assertEqual(self.preview("daywater_r01/" + leaf), "hold", leaf)
        self.assertEqual(self.preview("dayrise_r01/0.png"), "hold")

    def test_preview_wind_boundaries(self):
        for leaf in ("0_rigid_0.png", "5_flex_143.png"):
            self.assertEqual(self.preview("wind_r02/" + leaf), "delete")
        for leaf in ("0.png", "6_rigid_0.png", "5_flex_144.png", "0_test_1.png"):
            self.assertEqual(self.preview("wind_r02/" + leaf), "hold")

    def test_preview_protected_and_recorded(self):
        name = "daywater_r01/0.png"
        self.assertEqual(self.preview(name), "delete")
        self.assertEqual(self.answer(name, record_ref=True)["action"], "hold")
        self.assertEqual(self.answer(name, symlink=True)["action"], "hold")
        self.assertEqual(self.answer(name, bytes=SIZE+1)["action"], "hold")
        self.flags["tmp/" + name] = dict(st_nlink=2)
        self.assertEqual(self.preview(name), "hold")

    def test_preview_scope_requires_explicit_release_and_tmp_only(self):
        for change in (dict(release_hold=False), dict(tmp_only=False),
                       dict(targets=["build_r194"]), dict(targets=[""]), dict(targets=["daywater_r01/sub"])):
            with self.assertRaises(ValueError):
                self.preview("daywater_r01/0.png", **change)

    def test_future_preview_round_is_separate(self):
        name = "video_frames_canal_r03/0.png"
        for unit in (None, "preview_frames_canal"):
            self.assertEqual(self.preview(name, unit=unit, targets=["video_frames_canal_r03"]), "delete")
        with self.assertRaises(ValueError):
            self.preview(name, unit="preview_frames_canal", targets=["daywater_r01"])

    def test_mix_only_in_future_preview_folder(self):
        opts = dict(unit="preview_frames_pier_r04", targets=["video_frames_pier_r04"])
        for leaf in ("mix.wav", "mix_direct.wav", "mix_city_2.s16le", "mix.mp3"):
            self.assertEqual(self.preview("video_frames_pier_r04/" + leaf, **opts), "delete")
        for leaf in ("sound.wav", "mix.pcm", "mix.mp4", "track/mix.wav", "mix_.wav", "original.mp3"):
            self.assertEqual(self.preview("video_frames_pier_r04/" + leaf, **opts), "hold")
        self.assertEqual(self.preview("daywater_r01/mix.wav"), "hold")

    def test_audio_unit_is_explicit(self):
        wav = "morning_walk_r01.wav"
        opts = dict(unit=city.AUDIO_UNIT, targets=[wav])
        self.assertEqual(self.preview(wav, **opts), "delete")
        self.assertEqual(self.answer(wav, record_ref=True)["action"], "hold")
        self.assertEqual(self.answer(wav, symlink=True)["action"], "hold")
        self.assertEqual(self.preview("practice_walk_r01.wav", **opts), "hold")
        for changes in (dict(targets=["door_test_r01.wav"]), dict(tmp_only=False), dict(release_hold=False)):
            with self.assertRaises(ValueError):
                self.preview(wav, **{**opts, **changes})

    def test_completed_audio_pass_never_releases_builds_or_frames(self):
        for unit, (stamp, h, names) in city.HELD_AUDIO.items():
            record = "tmp/_janitor/" + stamp + "_result.json"
            self.directories.add(TMP / "_janitor")
            result = dict(unit=unit, plan_hash=h, held=sorted(names), partial=False,
                          errors=[], tmp_only=True, folder=str(ROOT))
            self.data[record] = json.dumps(result).encode()
            opts = dict(unit=unit, targets=sorted({n.rpartition("/")[0] for n in names}))
            for name in names:
                self.assertEqual(self.preview(name, **opts), "delete")
            extra = ("build_r182/Astrafora.exe", "build_r182/simmer.pcm", "gust_calm_r97/0.png")
            rows = [dict(path=n, bytes=SIZE, symlink=False, record_ref=False)
                    for n in [name, *extra]]
            answers = city.respond(dict(self.request, items=rows))["items"]
            self.assertEqual([a["action"] for a in answers], ["delete", "hold", "hold", "hold"])
            for change in (dict(partial=True), dict(held=[]), dict(plan_hash="changed")):
                self.data[record] = json.dumps(dict(result, **change)).encode()
                with self.assertRaises(ValueError):
                    self.preview(name, **opts)

    def trial(self, name, data=IMAGE, pins=(), images=None, **changes):
        self.data["tmp/" + name] = data
        self.directories.update((TMP / name).parents)
        row = dict(path=name, bytes=len(data), record_ref=False, symlink=False)
        row.update(changes)
        return city.classify_trial(row, TMP, set(pins), ({"beech"}, images or {}), {})

    def markers(self, directory):
        for f in ("main.cpp", "light.cu", "survey.hpp"):
            self.data["tmp/" + directory + "/" + f] = IMAGE

    def test_builds_require_known_round_and_markers(self):
        self.assertEqual(self.trial("build_r25/Astrafora.exe")["action"], "hold")
        for k in ("build_r25", "build_r193", "build_r194", "build_r195", "build_r00", "build_r025", "other"):
            self.markers(k)
            row = self.trial(k + "/Astrafora.exe")
            self.assertEqual(row["action"], "delete" if k in ("build_r25", "build_r193") else "hold")
            self.assertNotIn("sha256", row)

    def test_trial_holds_valuable_and_unknown_files(self):
        self.markers("build_r25")
        for n in ("Astrafora.glb", "light.obj", "kernel.hash", "main.cpp", "cut.mp4",
                  "notes.txt", "mine.exe", "sub/Astrafora.exe", "phonon.dll", "source.jpg"):
            self.assertEqual(self.trial("build_r25/" + n)["action"], "hold", n)
        for n in ("bc_r01/src/other.bin", "bc_r01/gpu_raw/beech.bin", "bc_r01/details/beech.png",
                  "bc_r01/encode.py", "rc01/Astrafora.exe", "tmp/../ignis.res", *city.EXPERIMENTS):
            self.assertEqual(self.trial(n)["action"], "hold", n)

    def test_trial_respects_references_and_link_attributes(self):
        name = "build_r12/ignis.res"
        self.markers("build_r12")
        for flags in (dict(record_ref=True), dict(symlink=True), dict(pins=["build_r12"]),
                      dict(pins=["build_r12/astrafora.exe"]), dict(bytes=1)):
            self.assertEqual(self.trial(name, **flags)["action"], "hold")
        for flags in (dict(st_nlink=2), dict(st_file_attributes=stat.FILE_ATTRIBUTE_READONLY),
                      dict(st_file_attributes=stat.FILE_ATTRIBUTE_REPARSE_POINT)):
            self.flags["tmp/" + name] = flags
            self.assertEqual(self.trial(name)["action"], "hold")

    def test_exact_build_copies_and_intermediates(self):
        self.markers("build_r12")
        with patch.object(city, "DLL_SHA", DIGEST):
            self.assertEqual(self.trial("build_r12/phonon.dll")["action"], "delete")
        dest = "resources/ignis/rug.jpg"
        self.data[dest] = IMAGE
        self.directories.update((ROOT / dest).parents)
        copies = {("rug.jpg", SIZE): [dest]}
        row = self.trial("build_r12/rug.jpg", images=copies)
        self.assertEqual((row["duplicate_path"], row["sha256"]), (dest, DIGEST))
        self.assertEqual(self.trial("build_r12/rug.jpg", data=b"x"*SIZE, images=copies)["action"], "hold")
        self.assertEqual(self.trial("bc_r01/bc7/beech.bin", b"x"*349552)["action"], "delete")

    def test_trial_is_opt_in_and_tmp_only(self):
        self.markers("build_r12")
        name = "build_r12/Astrafora.exe"
        self.trial(name)
        self.assertEqual(self.answer(name)["action"], "hold")
        self.request.update(unit=city.BUILD_UNIT, mode="plan")
        with self.assertRaises(ValueError):
            self.answer(name)
        self.request.update(tmp_only=True, release_hold=True)
        with self.assertRaises(ValueError):
            self.answer(name)
        self.request.update(release_hold=False)
        with patch.object(city, "trial_context", return_value=(set(), {})):
            self.assertEqual(self.answer(name)["action"], "delete")

    def test_two_formats_and_preview_without_size(self):
        idx = city.catalogue(ROOT)
        self.assertEqual(sum(len(ps) for bucket in idx.values() for ps in bucket.values()), 7)
        self.assertEqual(idx[(5, ".webp")][sha(b"thumb")], ["guide/site/v001/small/a2.webp"])
        self.assertEqual(idx[(4, ".mp4")][sha(b"film")], ["guide/site/v001/films/f02.mp4"])
        self.assertEqual(idx[(4, ".pdf")][sha(b"book")], ["guide/library/v001/map.pdf"])
        self.assertEqual(idx[(4, ".webp")][sha(b"webp")], ["guide/site/v001/plates/a2.webp"])

    def test_three_way_match(self):
        row = self.answer()
        self.assertEqual((row["action"], row["duplicate_path"], row["sha256"]),
                         ("delete", COPY, DIGEST))

    def test_alternative_registered_copy_if_first_missing(self):
        del self.data[COPY]
        self.assertEqual(self.answer()["duplicate_path"], "guide/masters/study_v046/plates/window.png")

    def test_equal_sizes_different_content(self):
        self.data["tmp/shot.png"] = b"x" * SIZE
        self.assertEqual(self.answer()["action"], "hold")

    def test_corrupt_or_missing_destinations(self):
        self.data[COPY] = b"x" * SIZE
        del self.data["guide/masters/study_v046/plates/window.png"]
        self.data["guide/masters/unlisted.png"] = IMAGE
        self.assertEqual(self.answer()["action"], "hold")

    def test_two_changed_files_do_not_override_the_ledger(self):
        self.data["tmp/shot.png"] = self.data[COPY] = b"y" * SIZE
        self.assertEqual(self.answer()["action"], "hold")

    def test_changed_size(self):
        self.assertEqual(self.answer(bytes=SIZE + 1)["action"], "hold")

    def test_reference_file_directory_and_url(self):
        for text in (r"Copy-Item .\tmp\SHOT.PNG -Destination x", "[photo](./tmp/shot.png#x)",
                     "試写は " + chr(96) + "tmp/shot.png" + chr(96)):
            self.data["README.md"] = text.encode()
            self.assertEqual(self.answer()["reason"], city.HOLD_REF)
        self.data["README.md"] = b"[x](../tmp/old%20work/) [y](tmp/front/)"
        self.assertEqual(self.answer("old work/shot.png")["reason"], city.HOLD_REF)
        self.assertEqual(self.answer("front/extra/shot.png")["reason"], city.HOLD_REF)
        self.assertNotEqual(self.answer("front2/shot.png")["reason"], city.HOLD_REF)

    def test_record_and_links_are_never_offered(self):
        self.assertEqual(self.answer(record_ref=True)["action"], "hold")
        self.assertEqual(self.answer(symlink=True)["action"], "hold")
        for attributes in (dict(st_nlink=2), dict(st_file_attributes=stat.FILE_ATTRIBUTE_REPARSE_POINT),
                           dict(st_file_attributes=stat.FILE_ATTRIBUTE_READONLY)):
            self.flags["tmp/shot.png"] = attributes
            self.assertEqual(self.answer()["action"], "hold")

    def test_destination_parent_link_is_held(self):
        self.flags["guide/masters"] = dict(st_file_attributes=stat.FILE_ATTRIBUTE_REPARSE_POINT)
        self.assertEqual(self.answer()["action"], "hold")

    def test_no_fallback_for_work_files_or_partial_sequences(self):
        self.request.update(mode="plan", release_hold=True, tmp_only=True)
        for name in ("build_r161/shot.png", "archive_r33/shot.png", "walk_film_r01/96.png",
                     "test.dll", "test.exe", "test.zip", "test.glb", "test.py", "notes.txt"):
            self.data["tmp/" + name] = IMAGE
            self.directories.add((TMP / name).parent)
            self.assertEqual(self.answer(name)["action"], "hold", name)

    def test_supplementary_file_needs_name_and_digest(self):
        self.data["tmp/index.html"] = self.data["tmp/other.html"] = b"book"
        self.assertEqual(self.answer("index.html", bytes=4)["action"], "delete")
        self.assertEqual(self.answer("other.html", bytes=4)["action"], "hold")

    def test_dangerous_source_names(self):
        for path in ("/a.png", "C:abc.png", "a/../shot.png", r"a\..\shot.png",
                     "a//shot.png", "x./shot.png", "a.png:stream", "NUL.png"):
            self.assertEqual(self.answer(path)["action"], "hold", path)

    def test_untrusted_ledger_paths(self):
        for name in ("../../tmp/shot.png", "something/outside.png",
                     "masters/study_v046/../../../tmp/shot.png"):
            self.dom["study_v046/files"]["originals"][0][0] = name
            self.persist_records()
            with self.assertRaises(ValueError):
                self.answer()

    def test_reject_repeated_records(self):
        self.dom["v001/masters"].append(["SHOT.png", SIZE, DIGEST])
        self.persist_records()
        with self.assertRaises(ValueError):
            self.answer()

    def test_reject_wrong_project_or_interface(self):
        for option in ({"interface": "unknown"}, {"project_key": "different"},
                       {"tmp": str(ROOT)}, {"write_policy": "all"}, {"mode": "execute"},
                       {"folder": str(ROOT.parent)}, {"capabilities": []}):
            with self.assertRaises(ValueError):
                city.respond({**self.request, **option, "items": []})


if __name__ == "__main__":
    unittest.main()
