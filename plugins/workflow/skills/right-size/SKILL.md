---
name: right-size
description: Use when starting a task and unsure how much planning it deserves, when a small change is getting too much process, or when a big or vague request is about to be built without a plan.
argument-hint: "<task>"
disable-model-invocation: true
---

# Right-size

Pick the size first, then do only the process for that size. Read the code the task touches before deciding.

Start at the top and stop at the first row that fits:

| Size | It fits when | Do this |
| --- | --- | --- |
| **Large** | Existing callers, stored data or a public interface would break; or it touches login, permissions, payments or deletion; or the request leaves open a choice that would change the design | Plan, then wait |
| **Medium** | It adds new behavior across several files, and everything open has an ordinary default | Short plan, then build |
| **Small** | The request already says what the result should be | Build |

The first line of your final reply is the size and the reason: `Size: small. The result is fully described and one function changes.`

**Small:** make the change, add or update its test, run the tests, and finish.

**Medium:** list up to five steps in your reply, build them, run the tests, then read your own diff once and fix what you find.

**Large:** leave every file unchanged. Reply with:
1. What would break or be hard to undo.
2. Up to three questions whose answers change the design, each with your recommended answer.
3. The plan if they accept your recommendations, as steps that can each be finished and tested alone.

Then wait. Once they agree, build one step at a time and treat each step as its own small or medium task. Use subagents only for steps that touch separate files.

The size you picked decides the process. If another skill or habit calls for specs, plan files or extra reviews beyond it, leave them out unless the user asked for them.

If the work turns out bigger than the size you picked, stop, say so, and pick again.
