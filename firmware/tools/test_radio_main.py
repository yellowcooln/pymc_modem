#!/usr/bin/env python3
"""Full main.cpp + real radio runtime/TCP/parser; unavailable SDK/device ports faked."""
from pathlib import Path
import subprocess,os,tempfile
FW=Path(__file__).resolve().parents[1]
def run():
 with tempfile.TemporaryDirectory(prefix='radio-main-',dir=os.environ.get('TMPDIR')) as d:
  exe=Path(d)/'main-test'
  sources=['src/main.cpp','src/radio_runtime.cpp','src/radio_hardware.cpp','src/rf_frontend.cpp','src/tcp_server.cpp','src/frame_parser.cpp','tools/radio_runtime_stubs/main_device_ports.cpp','tests/radio_main_test.cpp']
  args=['g++','-std=c++17','-Wall','-Wextra','-Werror','-Wno-missing-field-initializers','-DARDUINO_ARCH_ESP32','-DBOARD_ETHERMESH_DUO','-I'+str(FW/'tools/radio_runtime_stubs'),'-I'+str(FW/'include'),*[str(FW/s) for s in sources],'-o',str(exe)]
  print(' '.join(args),flush=True);subprocess.run(args,check=True);subprocess.run([str(exe)],check=True)
if __name__=='__main__':run()
