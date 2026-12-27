---
name: decision-trail
description: Use when requirements were settled in a conversation, interview or notes and must survive into a spec, tickets, code or tests, or when a settled decision changes.
argument-hint: "[record | check] [files]"
disable-model-invocation: true
---

# Decision trail

Give every decision an ID, then use the IDs to prove that nothing was dropped, softened or left out of date.

Do the part the user asks for. With no part named: if there is no `decisions.md`, do Record; otherwise do Check.

## Record

Write `decisions.md` beside the spec, or in the project root if there is no spec:

```markdown
# Decisions

| ID | Decision | Status |
| --- | --- | --- |
| D-001 | Retry failed messages twice, after 3 s and then 9 s. | current |
| D-002 | New tab shortcut is Alt+T. | replaced by D-003 |
| D-003 | New tab shortcut is Alt+N, because Alt+T clashes with screen readers. | current |
```

- One row for each answer that affects what gets built. Split an answer that holds two separate decisions.
- Keep exact numbers, names, quoted text, limits, and what was ruled out ("not localStorage").
- IDs are permanent. When a decision changes, add a new row and mark the old one `replaced by D-…`. Leave other IDs out of the Decision column, because Check reads one ID per row.
- Record only what the user decided. List anything unclear or contradictory under `## Open questions`, and ask about it.

## Carry

When you write or edit a spec, ticket or test, end each statement that carries a decision with its ID, such as `(D-001)`. In code, put the ID in the name of the test that proves it.

When a decision changes, search the project for the old ID and update every place that has it.

## Check

1. **Find missing and outdated IDs.** Do this for each stage that exists (spec, tickets, tests), with that stage's files in place of `spec.md`:

   ```sh
   grep -rohE 'D-[0-9]+' spec.md | grep -vwFf - decisions.md
   grep '| replaced by D-' decisions.md
   ```

   The first command prints the decisions whose ID is absent: every `current` one it prints is missing. The second lists the replaced decisions: search the stage for each of their IDs, and any hit is outdated.

   If a stage has no IDs yet, match its statements to the decisions by meaning.
2. **Find weakened wording.** Read each decision next to the text that carries its ID. "Retry twice, after 3 s and 9 s" has been weakened if the ticket says "support retry". An ID alone proves nothing.
3. **Report** only the problems, then one line of totals:

   | Decision | Where | Problem | Fix |
   | --- | --- | --- | --- |
   | D-001 | tickets/04 | weakened: no wait times | "Retry twice, after 3 s and then 9 s" |

   `21 of 22 current decisions are fully covered in the spec, 22 of 22 in the tickets, 9 of 22 in tests.`

Check changes nothing. Offer to apply the fixes.
