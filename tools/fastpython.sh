# Sourced by the shell tools: put the real python3's directory first on PATH.
# A pyenv/asdf shim runs shell scripts on every start (2.9 s per call measured
# at load 20, against 0.04 s for the interpreter), and these scripts start
# python3 many times. The command word stays `python3`, so build.ninja and the
# tools behave the same; only the lookup skips the shim.
_ffta2_py=$(python3 -c 'import os, sys; print(os.path.dirname(os.path.realpath(sys.executable)))' 2>/dev/null || true)
if [ -n "$_ffta2_py" ] && [ -x "$_ffta2_py/python3" ]; then
  PATH="$_ffta2_py:$PATH"
  export PATH
fi
unset _ffta2_py
