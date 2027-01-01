---
name: netlify-launch
description: Use before turning an approved mockup into a live website on Netlify, connecting a domain, choosing a plan or handing a site to a client, and when a Netlify site is paused, out of credits, or a bad deploy went live.
---

# From mockup to live site on Netlify

Checked against Netlify's documentation in January 2027. Prices change: confirm on the [credits page](https://docs.netlify.com/manage/billing/billing-for-credit-based-plans/how-credits-work/).

## Decide before launch

**Whose account?** A paying client's site belongs in the client's own team, with the client's payment method and you as a member. In your own free team, one busy mockup can use up the credits and take the client's site down with it.

**What does it cost?** For teams on credits:

| Use | Credits |
| --- | --- |
| Production deploy | 15 each |
| Draft, preview or branch deploy | 0 |
| Traffic | 20 per GB |
| Requests | 2 per 10,000 |

Free has 300 a month and **stops at zero: every site in the team shows "Site not available"** until the next cycle or an upgrade. So 20 production deploys use the month with nothing left for visitors. Work on drafts and publish finished changes together. Older accounts may be on a legacy plan with other limits; check Billing.

## Launch list

Stop and ask for anything missing. Do not invent it.

- [ ] Real text, prices, hours, photos with permission, and approval in writing
- [ ] **Mockup leftovers removed:** the concept label, `noindex` in the pages **and** in `_headers`, demo form messages. Search the folder for `noindex`, `concept`, `mockup`, `demo`, `lorem`
- [ ] Forms: `name`, `data-netlify="true"`, a honeypot field, a thank-you page, an email notification to the client. Send a test, and confirm the client received it
- [ ] Privacy notice if the site collects personal data, and consent if it uses tracking
- [ ] `404.html`, `sitemap.xml`, `robots.txt`, page titles and descriptions
- [ ] Redirects (301) from the old site's addresses, so search results keep working
- [ ] Large images and video reduced, because traffic costs credits
- [ ] No keys in the published folder. Secrets go in environment variables

## Domain

1. The domain stays registered to the client. Write down the current DNS records first, **above all the email (MX, SPF, DKIM) records**. Moving the nameservers without copying them stops the client's email.
2. Changing only the website records is the safest choice. Use the exact values Netlify shows.
3. Lower the record's time to live a day before. Wait for the certificate, then check both `www` and the bare domain.

## Publish and prove it

Ask before the production deploy. Then, not logged in, check: the home page and one inner page open, `curl -sI` shows no `x-robots-tag: noindex`, the form reaches the client, and an old address redirects.

**If a bad version goes live,** republish the last good one from the Deploys page first, and fix the cause after.

## Hand over

Leave one page: where the site, domain and email live, who pays for what, how to change text, how to go back a version, and what happens when credits run out.
