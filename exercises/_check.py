"""Shared helper for the exercise checks of "C++ for Beginners". You do not need to read or change this file.

Each exercise folder has a check.py. Run it inside that folder:
    python3 check.py                 checks starter.cpp (your work)
    python3 check.py solution.cpp    checks the solution
(On Windows type python instead of python3.)

It compiles the file with g++ (or clang++) using -std=c++20 -Wall -Wextra, runs the tests and prints PASS or FAIL
for each one, in plain English. It needs no internet and no API key.
"""
import os
import shutil
import subprocess
import sys
import tempfile

FLAGS = ['-std=c++20', '-Wall', '-Wextra']
EXE = '.exe' if os.name == 'nt' else ''


def compiler():
    for c in ('g++', 'clang++'):
        if shutil.which(c):
            return c
    print('FAIL  no C++ compiler found. Install g++ (lesson 2 shows how), then run this again.')
    sys.exit(1)


class CompileError(Exception):
    pass


class Check:
    def __init__(self, check_file, default='starter.cpp'):
        self.dir = os.path.dirname(os.path.abspath(check_file))
        name = sys.argv[1] if len(sys.argv) > 1 else default
        self.target = os.path.abspath(os.path.join(self.dir, name))
        self.name = os.path.basename(self.target)
        self.tests = []
        self.tmp = tempfile.mkdtemp(prefix='cppcheck-')
        self._built = {}

    # ---------- building ----------
    def _compile(self, src_path, key):
        if key in self._built:
            return self._built[key]
        exe = os.path.join(self.tmp, key + EXE)
        src = os.path.relpath(src_path, self.dir) if src_path.startswith(self.dir + os.sep) else src_path
        r = subprocess.run([compiler()] + FLAGS + [src, '-o', exe], capture_output=True, text=True, cwd=self.dir)
        if r.returncode != 0:
            text = r.stderr.replace(self.dir + os.sep, '').replace(self.tmp + os.sep, '')
            err = [l for l in text.splitlines() if 'error' in l] or text.splitlines()
            self._built[key] = CompileError('\n'.join(err[:3]))
        else:
            self._built[key] = exe
        return self._built[key]

    def _exe(self, src_path, key):
        exe = self._compile(src_path, key)
        if isinstance(exe, CompileError):
            raise exe
        return exe

    def _run(self, exe, stdin='', args=(), timeout=10):
        try:
            r = subprocess.run([exe] + list(args), input=stdin, capture_output=True, text=True, timeout=timeout, cwd=self.dir)
        except subprocess.TimeoutExpired:
            raise AssertionError(f'the program did not finish in {timeout} seconds (is a loop never ending, or is it waiting for input?)')
        return r

    def source(self):
        return open(self.target, encoding='utf-8').read()

    def program(self, stdin='', args=(), timeout=10):
        """Compile the file, run it (with this text typed as input) and return what it printed."""
        r = self._run(self._exe(self.target, 'program'), stdin, args, timeout)
        if r.returncode not in (0,) and not r.stdout:
            raise AssertionError(f'the program stopped with exit code {r.returncode}. {r.stderr.strip()[:200]}')
        return r.stdout

    def run_program(self, stdin='', args=(), timeout=10):
        """Like program(), but returns the whole result (stdout, stderr, returncode)."""
        return self._run(self._exe(self.target, 'program'), stdin, args, timeout)

    def values(self, exprs, setup='', includes=''):
        """Call your functions: compiles a small test program that includes your file (its main is renamed, so it
        does not run) and prints each C++ expression on its own line. Returns the printed lines."""
        key = 'values%d' % len(self._built)
        body = ''.join(f'    std::cout << ({e}) << "\\n";\n' for e in exprs)
        code = (f'#define main learner_main\n#include "{self.target}"\n#undef main\n#include <iostream>\n#include <iomanip>\n'
                f'{includes}\nint main() {{\n    std::cout << std::boolalpha << std::setprecision(10);\n{setup}\n{body}    return 0;\n}}\n')
        p = os.path.join(self.tmp, key + '.cpp')
        open(p, 'w', encoding='utf-8').write(code)
        r = self._run(self._exe(p, key))
        if r.returncode != 0:
            raise AssertionError(f'the test program stopped with exit code {r.returncode}. {r.stderr.strip()[:200]}')
        return r.stdout.splitlines()

    # ---------- tests ----------
    def test(self, name):
        def add(fn):
            self.tests.append((name, fn))
            return fn
        return add

    def done(self):
        print(f'Checking {self.name}\n')
        failed = 0
        compile_msg = None
        for name, fn in self.tests:
            try:
                fn()
                print(f'PASS  {name}')
            except CompileError as e:
                failed += 1
                compile_msg = str(e)
                print(f'FAIL  {name}\n      your file does not compile yet')
            except AssertionError as e:
                failed += 1
                print(f'FAIL  {name}\n      {e}')
        if compile_msg:
            print('\ng++ says:\n' + compile_msg)
        print(f'\n{len(self.tests) - failed} of {len(self.tests)} checks pass.' +
              (' Well done!' if not failed else ' Fix the first FAIL, save, and run this again.'))
        shutil.rmtree(self.tmp, ignore_errors=True)
        sys.exit(1 if failed else 0)


def same(got, want, what):
    """Fail with a clear message when got is not want."""
    if got != want:
        raise AssertionError(f'{what}: expected {want!r}, got {got!r}')


def has(text, part, what='the output'):
    if part not in text:
        shown = text.strip().replace('\n', ' | ')
        raise AssertionError(f'{what} should contain {part!r}, but it was: {shown[:240]!r}')


def near(got, want, what, tol=1e-6):
    if abs(float(got) - float(want)) > tol:
        raise AssertionError(f'{what}: expected about {want}, got {got}')
