#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Run the hardware component host tests with ASan/UBSan; no device access."""
from pathlib import Path
import subprocess

ROOT = Path(__file__).resolve().parents[1]


def main():
    target = ROOT / '.esphome' / 'host-tests'
    target.mkdir(parents=True, exist_ok=True)
    common = ['clang++', '-std=c++20', '-O1', '-g', '-fsanitize=address,undefined',
              '-fno-omit-frame-pointer', '-I', str(ROOT)]
    tests = {
        'framebuffer': ['tests/test_framebuffer.cpp'],
        'rtc': ['-I', 'tests/rtc_stubs', 'tests/test_rtc.cpp', 'components/pcf8563/pcf8563.cpp'],
        'display': ['-I', 'tests/display_stubs', 'tests/test_display.cpp',
                    'components/m5paper_display/m5paper_display.cpp'],
        'touch': ['-I', 'tests/touch_stubs', 'tests/test_touch.cpp',
                  'components/gt911/touchscreen/gt911_touchscreen.cpp'],
        'ui': ['-I', 'tests/ui_stubs', '-I', 'tests/display_stubs', 'tests/test_ui.cpp'],
    }
    for name, arguments in tests.items():
        binary = target / name
        subprocess.run(common + arguments + ['-o', str(binary)], cwd=ROOT, check=True)
        subprocess.run([str(binary)], cwd=ROOT, check=True)


if __name__ == '__main__':
    main()
