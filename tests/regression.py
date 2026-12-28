"""Run with python3 tests/regression.py on Linux or WSL."""
import os
from pathlib import Path
import subprocess
import tempfile
import time


def run(name, data="", *args, status=0):
    result = subprocess.run(["./" + name, *args], input=data, text=True,
                            capture_output=True, timeout=25)
    assert result.returncode == status, result.stderr
    return result.stdout


def test():
    cpu = run("cpu_scheduling", "3 0 2 5 6 1 1")
    rr = cpu.split("RR:")[1].split("SJF:")[0]
    assert "P1 0 6 8 8 2 0" in rr and "P2 2 1 3 1 0 0" in rr
    assert "P3 5 1 6 1 0 0" in rr
    assert run("cpu_scheduling", "1 4 10000").count("P1 4 10000 10004 10000 0 0") == 3
    rr = run("cpu_scheduling", "3 0 2 1 4 1 1").split("RR:")[1].split("SJF:")[0]
    assert "P3 1 1 3 2 1 1" in rr
    run("cpu_scheduling", "1 0 0", status=1)

    state = "2 1 1 1 3 2 1 "
    assert "P1 P0" in run("bankers_algorithm", state)
    for request, message, status in [("0 1", "unsafe", 0), ("1 1", "Granted", 0),
                                     ("0 2", "unavailable", 0), ("1 2", "Invalid", 1)]:
        assert message in run("bankers_algorithm", state + request, "--request", status=status)

    for i in (1, 2):
        Path(f"file{i}.txt").write_text(str(i) * 100)
    output = run("1A", "1 2")
    assert "1" * 100 in output and "2" * 100 in output
    os.mkfifo("myfifo")
    with subprocess.Popen(["./fifo_reader"], stdout=subprocess.PIPE) as reader:
        with open("myfifo", "wb") as fifo:
            fifo.write(b"x" * 1023 + b"\0one\0two\0")
        output = reader.communicate(timeout=5)[0]
        assert b"x" * 1023 in output and b"Received: one\nReceived: two" in output

    Path("file.txt").write_text("a" * 5000)
    assert run("reader_writer_readers_preference").count("a" * 5000) == 5
    with subprocess.Popen(["stdbuf", "-oL", "./reader_writer_writers_preference"],
                          stdout=subprocess.PIPE) as workers:
        time.sleep(5)
        assert workers.poll() is None
        workers.terminate()
        log = workers.communicate(timeout=5)[0]
        assert b"starts writing" in log and b"starts reading" in log
    log = run("dining_philosophers")
    for i in range(5):
        assert log.count(f"Philosopher {i} is eating") == 2


if __name__ == "__main__":
    sources = list((Path(__file__).resolve().parents[1] / "os_concepts").rglob("*.c"))
    with tempfile.TemporaryDirectory() as directory:
        os.chdir(directory)
        for source in sources:
            subprocess.run(["gcc", "-std=gnu11", "-Wall", "-Wextra", str(source),
                            "-pthread", "-o", source.stem], check=True)
        test()
        print(f"Built {len(sources)} programs. Regression checks passed.")
