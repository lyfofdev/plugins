---
name: mockup-website
description: Use before building a mockup, concept, demo or pitch website for a client or business, including one that does not know about it yet, and when a mockup looks generic, could be mistaken for the real site, or uses made-up details.
---

# A mockup that wins the work

A mockup answers one question for the owner: "Would this be better for my business than what I have?" It is not the finished site.

## Before building

Find out, or state your assumption: what the business does, who its customers are, the one action the site should bring (call, book, order, visit), and what is weak about its current site. Use the real public facts you were given. **List everything you invented.**

## Keep it honest

The business has not agreed to this yet, and a stranger could find the page.

- A small, always visible label: "Design concept by <your name>. Not the official website."
- **No invented reviews, ratings, awards, prices, staff or certificates.** Show the layout with "Customer review goes here". Invented praise with a name on it is the thing owners object to most.
- Do not copy their logo, photos or text from elsewhere without permission. Use the name in plain type, and your own shapes, color and licensed pictures.
- Forms collect nothing: no `data-netlify`, no outside `action`. On submit, show "This is a demo. Nothing was sent."
- No real phone or email links unless the owner supplied them. No tracking scripts.
- `<meta name="robots" content="noindex, nofollow">` on every page.

## Make it about them

- Open with what only this business could say, not "Welcome" or "Quality you can trust".
- Take color, type and shapes from their trade, place and products. If the page would fit a competitor by swapping the name, it is not done.
- **Design the phone version first.** The owner will open your link on a phone, probably from a chat.
- Show one thing they do not have and would want, such as today's opening hours, a clear menu or an easy booking step, and make that part work.
- Build one excellent page, not five thin ones.
- Without photos, use strong type, color and illustration. Gray boxes look broken.

## Build

- Plain HTML and CSS in a `site/` folder is enough. Keep files local so nothing breaks in the meeting.
- Add `og:title`, `og:description` and a 1200x630 `og:image` so the link looks good in a chat. Say "concept" in the title.
- Text contrast at least 4.5 to 1, tap targets at least 44 px, visible focus, real `alt` text, no sideways scrolling at 360 px.

## Before sharing

1. Look at it at 390 px and 1280 px wide.
2. Click everything. A dead button in a pitch is worse than no button.
3. Give the user a short list: what is invented, what to ask the owner for, and two sentences to send with the link.

To put it online, use the `netlify-mockups` skill if it is available.
