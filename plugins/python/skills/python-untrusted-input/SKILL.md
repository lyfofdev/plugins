---
name: python-untrusted-input
description: Use before writing Python that runs another program with subprocess, saves uploads, unpacks zip or tar files, or reads pickle, YAML or XML from users, and when converters hang, leave processes or temporary files behind.
---

# Files, archives and programs in Python

## Run another program

`subprocess.run(timeout=...)` stops only the program it started. **Its children keep running**, and can keep the call itself waiting. Run it in its own group and stop the group:

```python
def run_limited(cmd: list[str], timeout: float, cwd: str) -> bytes:
    """Run cmd. On timeout, error or cancel, stop it and everything it started."""
    with tempfile.TemporaryFile() as out:
        p = subprocess.Popen(cmd, cwd=cwd, stdin=subprocess.DEVNULL, stdout=out,
                             stderr=subprocess.STDOUT, start_new_session=True)
        try:
            code = p.wait(timeout)
        finally:
            with contextlib.suppress(ProcessLookupError, PermissionError):
                os.killpg(p.pid, signal.SIGKILL)
            p.wait()
        out.seek(0)
        log = out.read(64_000)
    if code:
        raise subprocess.CalledProcessError(code, cmd[0], log)
    return log
```

- Pass a list, never `shell=True`. Split a command from settings with `shlex.split`.
- User text that starts with `-` is read as an option. Use a path you made, or put `--` before it if the program supports that.
- Output goes to a file, so a noisy program cannot fill memory or block. A file is still unlimited on disk, so also limit size and run untrusted converters in a container without network.
- **Exit code 0 is not proof.** Check that the output exists, is not empty and is the type you expect.
- Log the program's message, and show the user a general one. It can contain paths and secrets.
- This is for Linux and Mac. Windows needs a job object.

## Save an upload

1. Work in a new `tempfile.TemporaryDirectory()` for each request. It is removed on every path, including errors. **Put the input there, not in the output folder.**
2. Make the file name yourself, for example `uuid4().hex`. Keep the user's name only as text.
3. Limit the size **while reading**. Check the type from the content, not the name or the browser's claim.
4. Give input and output different names, so converting `x.png` to PNG does not overwrite itself.
5. Move the finished file into place with `os.replace`. It is instant only within one disk, so create the temporary folder next to the target when that matters.

## Unpack an archive

- Tar: `tar.extractall(dest, filter="data")`. It is the default from Python 3.14, so write it out for older versions. Keep Python patched; several ways around it were fixed in 2025.
- Zip: `extractall` removes `..`, but **nothing limits the unpacked size**. Count files and bytes while copying out, and stop at a limit. The sizes written in the archive can lie.
- Extract into a new empty folder. Do not follow links found inside.

## Read data

| Never on untrusted data | Use |
| --- | --- |
| `pickle`, `shelve`, `joblib.load`, `torch.load` with `weights_only=False` | JSON, or a format without code such as safetensors |
| `yaml.load` | `yaml.safe_load` |
| `eval`, `exec` | `ast.literal_eval` with a length limit, or a real parser |
| XML with default settings | `defusedxml`, with a size limit |

## Before you finish

Test with: a program that hangs **and starts a child**, one that fails, one that says success but writes nothing, two uploads with the same name, and `../../x`. Afterwards check that no process and no temporary file is left.
