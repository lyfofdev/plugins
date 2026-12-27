---
name: nodejs-files
description: Use before writing Node.js code that reads, writes, uploads, downloads, unzips or streams files, or takes a file name from a user, and when fixing path traversal, memory or half-written file problems.
---

# Files and streams in Node.js

- **Join streams with `pipeline`** from `node:stream/promises`. `.pipe()` loses errors and leaks open files.
- **Stream anything large.** `readFile` holds the whole file in memory for each request.
- **Set limits** on upload, body and unzipped sizes, and count bytes while streaming.

## A file name from a user

```js
const base = await fs.realpath('./reports');
const file = path.resolve(base, name);
if (path.dirname(file) !== base) throw new BadRequest('Invalid name');
```

- This allows only files directly in the folder. For subfolders, check that `path.relative(base, file)` neither starts with `..` nor is absolute. `file.startsWith(base)` also accepts `reports-private`.
- If you also limit the characters, the files already there must still match. Look at the folder first: `may.txt` contains a dot.
- If users can create links in the folder, compare the `realpath` of the file too.
- For uploads, prefer a name you generate, and keep the original only as text.

## Writing safely

- Write to a temporary file **in the same folder**, then `rename`. Readers then never see half a file.
- Remove the temporary file if anything fails.
- To refuse overwriting, create with the `wx` flag and handle `EEXIST`. Checking first and writing later lets two callers collide.
- Local disk belongs to one copy of the service and often disappears on deploy. Tell the user if saved files need shared storage.

## Before you finish

Try `../secret.txt`, `..%2Fsecret.txt`, a missing file, a real file that was there before, an upload over the limit, and a download the client abandons.
