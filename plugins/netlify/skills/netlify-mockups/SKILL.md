---
name: netlify-mockups
description: Use before putting a mockup, preview, demo or draft website on Netlify, writing a Netlify deploy script, or sending a client a netlify.app link, and when a client cannot open the link, sees a login page, or the Netlify CLI fails.
---

# Share a mockup on Netlify

Checked against Netlify's documentation in January 2027.

## The trap: it opens for you and not for the client

Teams created since 28 July 2026 start with **new projects private**. You are logged in, so you see the site. The client sees a no-access page. Three facts decide what to do:

- **Production and previews have separate visibility.** "Make public" changes production only. Draft links stay private.
- On Free and Personal plans nobody can be invited and there is **no password option**. Public, or only you.
- A draft deploy costs nothing. **Each production deploy costs 15 credits**, Free has 300 a month, and at zero **every site in the team goes offline**.

## Steps

1. **Ask before publishing.** Say which folder, which account, and that anyone with the link will be able to open it.
2. Check the page with the `mockup-website` rules if you have them: labelled as a concept, `noindex`, nothing invented shown as real, forms that send nothing.
3. Add `site/_headers`, because drafts are not always kept out of search:
   ```
   /*
     X-Robots-Tag: noindex, nofollow
   ```
4. Create the project once, then publish drafts under a fixed name so the link never changes:
   ```
   SITE=concept-$(openssl rand -hex 4)               # first time only; note it down
   netlify sites:create --name "$SITE"               # first time only; links this folder
   netlify deploy --no-build --dir site --alias review
   ```
   The link is `https://review--$SITE.netlify.app`. In a script, save the name to a file after the first run and read it back. Run the second line again for each change: it is free. Keep the name neutral and random, not the business name: it must be unique on all of Netlify, and nobody should guess it.
   - Older CLI versions have no `--no-build`; leave it out if it is refused.
5. **The user opens previews to the client:** in Netlify, Project configuration > General > Visitor access > Project visibility, set **previews** to public. Teams created before that date may already be public. This is their account setting, so tell them; do not change it yourself.
6. **Check it as a stranger.** This is the step that catches the trap:
   ```
   node <this skill's folder>/scripts/check-link.mjs "https://review--$SITE.netlify.app" --expect "text from your page"
   ```
   It opens the link without your login and checks access, `noindex`, the mockup label, phone settings and missing files. If a script does the deploy, copy `check-link.mjs` next to it and run it last. Do not say "ready to send" until it passes.
7. Ask the user to open it on a phone that is not logged in to Netlify.

Write these steps into any notes you leave, above all step 5.

## When the CLI fails

| Problem | Fix |
| --- | --- |
| `Cannot read properties of undefined (reading 'prototype')` | An old CLI on Node.js 25 or later. Update the CLI, or run it with an older Node.js |
| Asks questions and a script hangs | Create the project first, then pass `--site <id>` |
| Not logged in | The user runs `netlify login`. Never ask for a token in chat |
| A failed deploy printed a long log | It may contain the login token. Do not paste it anywhere |
| "Site not available" | The team is out of credits |

`netlify deploy --allow-anonymous` gives a link without an account, but it disappears after one hour unless claimed, so it does not suit a client.

## Afterwards

If the answer is no, or after about a month of silence, suggest deleting the project. If it is yes, use the `netlify-launch` skill.
