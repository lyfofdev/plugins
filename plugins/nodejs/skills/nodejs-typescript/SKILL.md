---
name: nodejs-typescript
description: Use before running TypeScript directly with Node.js or choosing between node, tsx and a build step, and when fixing ERR_UNSUPPORTED_TYPESCRIPT_SYNTAX, enum, tsconfig paths or .ts import errors.
---

# Running TypeScript in Node.js

| Node | `node file.ts` |
| --- | --- |
| 22.18 and later, 23.6 and later | On by default |
| Earlier 22 | Needs `--experimental-strip-types`, or use `tsx` |

Check the version that runs in production (Dockerfile, `engines`), not only the local one.

Node **removes** the types and runs what is left. It does not check them, and it does not read `tsconfig.json`:

| This fails or is ignored | Do this |
| --- | --- |
| `enum`, `namespace` with code, `constructor(private x)` | A `const` object with `as const`, plain modules, and ordinary fields |
| `import { User }` where `User` is a type | `import type { User }` |
| `import './db'` or `'./db.js'` for a `.ts` file | `import './db.ts'` |
| `paths` such as `@/lib/db` | `"imports": { "#lib/*": "./lib/*" }` in `package.json` |
| `.tsx` files | A build step or `tsx` |
| `.ts` files inside `node_modules` | Publish JavaScript |

`--experimental-transform-types`, which allowed enums, was removed in Node 26. Use `tsx` if a project depends on enums.

Settings that make the editor and `tsc` agree with Node: `"erasableSyntaxOnly": true`, `"verbatimModuleSyntax": true`, `"allowImportingTsExtensions": true`, `"noEmit": true`, `"module": "nodenext"`.

## Which to choose

- Scripts, tools and small services: `node file.ts`.
- Libraries, or code that needs any row above: a build step.
- Keep a working build unless the user asks to remove it.

## Before you finish

Run `tsc --noEmit` separately, because nothing else checks the types. Then run the program itself with the production version of Node.
