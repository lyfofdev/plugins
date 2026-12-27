---
name: clerk-setup
description: Use before adding Clerk to an app or changing its provider, sign-in or sign-up pages, header buttons, user menu, or proxy or middleware file, and when a build fails after adding Clerk.
---

# Set up Clerk in Next.js

Check the version of `@clerk/nextjs` (or the Clerk package in use) first. This describes the current release, version 7, also called Core 3; Clerk's older examples differ. For anything not covered, add `.md` to any `https://clerk.com/docs/…` address. On version 6 or earlier, use `<SignedIn>` and `<SignedOut>` in place of `<Show>`.

`proxy.js` (`middleware.js` on Next.js 15 and earlier) only lets Clerk read the session:

```js
import { clerkMiddleware } from '@clerk/nextjs/server';
export default clerkMiddleware();
export const config = {
  matcher: [
    '/((?!_next|[^?]*\\.(?:html?|css|js(?!on)|jpe?g|webp|png|gif|svg|ttf|woff2?|ico|csv|docx?|xlsx?|zip|webmanifest)).*)',
    '/(api|trpc)(.*)',
  ],
};
```

In the root layout, `<ClerkProvider>` goes inside `<body>`:

```jsx
<ClerkProvider>
  <header>
    <Suspense>
      <Show when="signed-out"><SignInButton /><SignUpButton /></Show>
      <Show when="signed-in"><UserButton /></Show>
    </Suspense>
  </header>
  {children}
</ClerkProvider>
```

`<SignedIn>` and `<SignedOut>` no longer exist in version 7, and importing them fails the build.

Sign-in and sign-up are catch-all pages, `app/sign-in/[[...sign-in]]/page.jsx` and `app/sign-up/[[...sign-up]]/page.jsx`, each rendering `<Suspense><SignIn /></Suspense>` or `<SignUp />`. Set `NEXT_PUBLIC_CLERK_SIGN_IN_URL=/sign-in` and `NEXT_PUBLIC_CLERK_SIGN_UP_URL=/sign-up`.

**The `<Suspense>` boundaries matter.** With `cacheComponents: true` (the default for new Next.js 16 apps), the build fails wherever a session is read outside one: server-rendered `<Show>`, the two pages above, and any component that calls `auth()` to display something.

This only shows who is signed in. Each protected page, route and action needs its own `await auth.protect()`.

## Before you finish

Run the build. Write variable names, without values, in `.env.example`: `NEXT_PUBLIC_CLERK_PUBLISHABLE_KEY` and `CLERK_SECRET_KEY`. Tell the user to add the real keys from the Clerk dashboard themselves.
