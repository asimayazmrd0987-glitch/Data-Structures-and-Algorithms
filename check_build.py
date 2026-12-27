"""Run from any folder with Python 3 and g++ available."""
from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess

root = Path(__file__).resolve().parent
errors = []
compiled = checked = 0
with TemporaryDirectory() as tmp:
    for file in sorted(root.rglob("*")):
        if file.suffix == ".py":
            try:
                compile(file.read_bytes(), str(file), "exec")
                checked += 1
            except SyntaxError as exc:
                print(exc)
                errors.append(file)
        if file.suffix not in (".cpp", ".cc", ".cxx") or "Calculator" in file.parts:
            continue
        result = subprocess.run(["g++", "-std=c++17", "-Wall", "-Wextra",
                                 "-pedantic-errors", str(file), "-o", str(Path(tmp)/"demo.exe")])
        if result.returncode:
            errors.append(file)
        else:
            compiled += 1
print(compiled, "console builds,", checked, "Python syntax checks")
for file in errors:
    print("Failed:", file.relative_to(root))
raise SystemExit(bool(errors))
