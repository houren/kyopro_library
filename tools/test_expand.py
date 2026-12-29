import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

import expand


class ExpansionTest(unittest.TestCase):
    def test_workspace(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp) / "kyopro_library"
            lib = root / "library"
            lib.mkdir(parents=True)
            source = root.parent / "a.cpp"
            source.write_text('#include <atcoder/all>\n#include "kyopro_library/library/a.cpp"\n'
                              '#include <library/b.cpp>\n', encoding="utf-8")
            (lib / "a.cpp").write_text('#pragma once\n#include "b.cpp"\nint a;\n')
            (lib / "b.cpp").write_text('#pragma once\nint b;\n')
            with patch.multiple(expand, ROOT=root, LIB=lib):
                acl = "#include <atcoder/all>\n"
                link = "// https://github.com/houren/kyopro_library\n"
                body = "int b;\nint a;\n"
                self.assertEqual(expand.expand(source), acl + link + body)
                self.assertEqual(expand.expand(source, repo_link=False), acl + body)
                source.write_text(acl)
                self.assertEqual(expand.expand(source), acl)
                source.write_text('#include "library/missing.cpp"\n')
                with self.assertRaisesRegex(ValueError, "missing.cpp"):
                    expand.expand(source)


if __name__ == "__main__":
    unittest.main()
