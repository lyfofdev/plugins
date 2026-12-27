---
name: nextjs-production
description: Use before deploying, self-hosting or launching a Next.js app, and when updating for security advisories or fixing "Failed to find Server Action", missing chunks after a deploy, memory growth or stale pages across servers.
---

# Next.js in production

## 1. Patch level

Next.js and React Server Components had several **critical remote code execution** fixes in 2025 and 2026. Check this before anything else:

- As of December 2026, use at least **16.4.5** or **15.5.29**, and the latest patch of that line if there is a newer one. Versions 14 and earlier need an upgrade.
- Run the package manager's audit, and look at `https://github.com/vercel/next.js/security/advisories`.
- If the app ran an affected version in public, tell the user. After updating, they should replace its secrets and check the logs.
- Several fixes were for proxy bypasses. That is why each page and action checks permission itself.

## 2. Several copies, or rolling deploys

| Problem | Fix |
| --- | --- |
| "Failed to find Server Action" | Build once and run that build everywhere. If each server builds, share `NEXT_SERVER_ACTIONS_ENCRYPTION_KEY`. |
| Missing chunks, broken navigation after a deploy | Set `deploymentId`, and keep the old version's static files for a while |
| Some copies show old pages | A shared cache: `cacheHandlers` for `use cache`, `cacheHandler` for the rest, with tags kept in the shared store |
| Different settings per environment need a rebuild | Read server variables at request time. `NEXT_PUBLIC_` values are fixed at build. |

Vercel handles these for you. On your own servers they are your job.

## 3. Self-hosting

- Use `output: 'standalone'` and copy `public` and `.next/static` beside it. Run it as a user without root rights.
- Put a reverse proxy in front for request size, slow clients and rate limits. Turn off its buffering for streamed pages.
- Restrict `images.remotePatterns` to exact hosts. A wildcard lets strangers use your server to fetch and resize anything.
- Memory that keeps growing: compare heap snapshots before blaming a version, and set a container limit.

## 4. Before launch

- Security headers, including a Content Security Policy tried first in report-only mode.
- `error.js`, `global-error.js` and `not-found.js`, with errors reported through `instrumentation.js`.
- Images through `next/image` with sizes, fonts through `next/font`, third-party scripts through `next/script`.
- Real-user measurements with `useReportWebVitals`. Lighthouse on your laptop is only a hint.

## Before you finish

Run the production build with `next start`, not the dev server. Report the installed version against the latest advisory, and which rows of the table apply here.
