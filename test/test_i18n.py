"""Checks the screen texts in i18n/ against the code that uses them.

Run from the repository root:  python3 -m unittest discover -s test -p 'test_*.py'
"""

import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
I18N = ROOT / "i18n"
SRC = ROOT / "src" / "kindle_remote"

# CrossPoint's generator (scripts/gen_i18n.py) accepts only KEY: "value" lines
# and blank lines: no comments, no YAML beyond that.
LINE = re.compile(r'^(STR_[A-Z0-9_]+): "((?:[^"\\]|\\.)*)"$')
OUR_KEY = re.compile(r"\bSTR_KINDLE_REMOTE[A-Z0-9_]*\b")


def read_fragment(path):
    keys = {}
    for number, line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        if not line.strip():
            continue
        match = LINE.match(line)
        if not match:
            raise AssertionError(f"{path.name}:{number}: not KEY: \"value\": {line!r}")
        key, value = match.groups()
        if key in keys:
            raise AssertionError(f"{path.name}:{number}: {key} appears twice")
        keys[key] = value
    return keys


def keys_used_in_code():
    used = set()
    for source in SRC.glob("*.[ch]*"):
        used.update(OUR_KEY.findall(source.read_text(encoding="utf-8")))
    return used


class TranslationFiles(unittest.TestCase):
    def setUp(self):
        self.english = read_fragment(I18N / "english.yaml")

    def test_every_fragment_has_the_crosspoint_format(self):
        for path in I18N.glob("*.yaml"):
            with self.subTest(path.name):
                read_fragment(path)

    def test_the_first_key_is_the_marker_apply_sh_looks_for(self):
        for path in I18N.glob("*.yaml"):
            with self.subTest(path.name):
                first = next(line for line in path.read_text(encoding="utf-8").splitlines() if line.strip())
                self.assertTrue(first.startswith("STR_KINDLE_REMOTE:"), first)

    def test_every_key_the_code_uses_has_an_english_text(self):
        missing = keys_used_in_code() - set(self.english)
        self.assertEqual(missing, set(), "used in src/ but missing from i18n/english.yaml")

    def test_every_english_text_is_used(self):
        unused = set(self.english) - keys_used_in_code()
        self.assertEqual(unused, set(), "in i18n/english.yaml but never used in src/")

    def test_translations_have_exactly_the_english_keys(self):
        for path in I18N.glob("*.yaml"):
            if path.name == "english.yaml":
                continue
            with self.subTest(path.name):
                self.assertEqual(set(read_fragment(path)), set(self.english))

    def test_no_text_is_empty(self):
        for path in I18N.glob("*.yaml"):
            for key, value in read_fragment(path).items():
                with self.subTest(f"{path.name} {key}"):
                    self.assertTrue(value.strip())


if __name__ == "__main__":
    unittest.main()
