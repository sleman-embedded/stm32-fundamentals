# Run the tests on the board and print the results.
# usage: python run_tests.py [--probe stlink|jlink] build/debug/tests.elf
import argparse
import socket
import subprocess
import sys
import time

MAGIC      = 0x7E57C0DE             # TTEST_MAGIC
STATE_DONE = 2                      # TTEST_STATE_DONE
TIMEOUT_S  = 5                      # the tests take less than a second

PROBES = {
    "stlink": ["-f", "interface/stlink.cfg"],
    "jlink":  ["-f", "interface/jlink.cfg", "-c", "transport select swd"],
}

# OpenOCD's TCL port: send a command, get its result (both end with 0x1a)
class OpenOCD:
    def __init__(self, probe):
        cmd = ["openocd"] + PROBES[probe] + ["-f", "target/stm32f4x.cfg"]
        self.process = subprocess.Popen(cmd, stdout=subprocess.DEVNULL,
                                        stderr=subprocess.DEVNULL)
        for _ in range(50):             # wait up to 5 s for the port
            if self.process.poll() is not None:
                break                   # OpenOCD stopped: no probe?
            try:
                self.sock = socket.create_connection(("127.0.0.1", 6666), timeout=0.1)
                self.sock.settimeout(None)
                return
            except OSError:
                time.sleep(0.1)
        print("Could not connect to OpenOCD (is the probe plugged in?)")
        self.process.kill()
        sys.exit(1)

    def cmd(self, command):
        self.sock.sendall(command.encode() + b"\x1a")
        data = b""
        while not data.endswith(b"\x1a"):
            data += self.sock.recv(4096)
        return data[:-1].decode().strip()

    def read_words(self, address, count):
        return [int(w, 16) for w in self.cmd(f"read_memory {address} 32 {count}").split()]

    def read_string(self, address):
        data = bytes(int(b, 16) for b in self.cmd(f"read_memory {address} 8 64").split())
        return data.split(b"\0")[0].decode()

    def close(self):
        self.cmd("shutdown")
        self.process.wait()


# the address of a symbol, from nm (module 2)
def symbol_address(elf, name):
    nm = subprocess.run(["arm-none-eabi-nm", elf], capture_output=True, text=True, check=True)
    for line in nm.stdout.splitlines():
        fields = line.split()
        if fields[-1] == name:
            return int(fields[0], 16)
    print("Symbol", name, "not found in", elf)
    sys.exit(1)

# function and line of an address, from addr2line
def function_at(elf, address):
    addr2line = subprocess.run(["arm-none-eabi-addr2line", "-f", "-s", "-e", elf, hex(address)],
                               capture_output=True, text=True, check=True)
    function, line = addr2line.stdout.splitlines()[:2]
    return f"{function} ({line.split()[0]})"     # drop "(discriminator 1)"

# which test was running, and where the CPU is now
def where_stuck(ocd, elf, results):
    running = ocd.read_words(results + 36, 1)[0]        # field 10: running
    ocd.cmd("halt")
    pc = int(ocd.cmd("reg pc").split()[-1], 16)
    xpsr = int(ocd.cmd("reg 16").split()[-1], 16)  # 16 = xPSR (the name changes)

    print(f"TIMEOUT in {ocd.read_string(running)}: stuck in {function_at(elf, pc)}")
    exception = xpsr & 0x1FF                # 0: none, 3: HardFault (row of the vector table)
    if exception:
        print(f"  inside exception {exception}")

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--probe", choices=PROBES, default="stlink")
    parser.add_argument("elf")
    args = parser.parse_args()

    results = symbol_address(args.elf, "ttest_results")

    ocd = OpenOCD(args.probe)
    if "Error" in ocd.cmd(f"program {args.elf} verify"):
        print("Programming failed")
        ocd.close()
        sys.exit(1)
    ocd.cmd("reset halt")
    ocd.cmd(f"mww {results} 0 2")           # clear magic and state of an old run
    ocd.cmd("resume")

    deadline = time.time() + TIMEOUT_S
    while True:
        magic, state = ocd.read_words(results, 2)
        if magic == MAGIC and state == STATE_DONE:
            break
        if time.time() > deadline:
            where_stuck(ocd, args.elf, results)
            ocd.close()
            sys.exit(1)
        time.sleep(0.2)

    _, _, total, failed, test, file, line, expected, actual = ocd.read_words(results, 9)

    if failed:
        print(f"{ocd.read_string(file)}:{line}: {ocd.read_string(test)}: "
              f"expected 0x{expected:08X}, got 0x{actual:08X}")
    print(f"{total} tests, {failed} failed")

    ocd.close()
    sys.exit(1 if failed else 0)

if __name__ == "__main__":
    main()
