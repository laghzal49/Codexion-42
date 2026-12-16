"""Bounded end-to-end smoke tests, using the standard library only."""
import collections
import pathlib
import subprocess

ROOT = pathlib.Path(__file__).resolve().parents[1]
BINARY = ROOT / "codexion"


def run(*args):
    return subprocess.run(
        [str(BINARY), *args], text=True, capture_output=True, timeout=10
    )


def check_scheduler(scheduler):
    result = run("5", "800", "100", "50", "50", "2", "20", scheduler)
    assert result.returncode == 0, result.stderr
    assert "burned out" not in result.stdout, result.stdout
    counts = collections.Counter(
        int(line.split()[1])
        for line in result.stdout.splitlines()
        if line.endswith(" is compiling")
    )
    assert counts == {i: 2 for i in range(1, 6)}, counts
    print(f"PASS: {scheduler}, five workers completed two compile operations")


def main():
    for scheduler in ("fifo", "edf"):
        check_scheduler(scheduler)
    invalid = run("5", "800", "100", "50", "50", "2", "20", "invalid")
    assert invalid.returncode != 0, invalid.stdout
    assert "Invalid scheduler" in invalid.stdout + invalid.stderr
    print("PASS: invalid scheduler rejected")


if __name__ == "__main__":
    main()
