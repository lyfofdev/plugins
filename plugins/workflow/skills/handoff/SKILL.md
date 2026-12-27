---
name: handoff
description: Use when stopping work, switching tools or people, running low on context, or returning to a project and asking what is left to do.
argument-hint: "[resume]"
disable-model-invocation: true
---

# Handoff

Leave the project so that anyone, in any tool, can continue from its files alone. If the request says `resume`, go to Resume.

## Save

1. **Check what is true.** Run the project's tests and look at `git status`. Trust the results over any log, plan or earlier message that says something is done.
2. **Update the plan.** Find every plan, task or to-do file. Tick each item you confirmed works, untick each item that does not, and leave the wording alone. If there is no such file, skip this step.
3. **Write `HANDOFF.md`** in the project root, replacing any earlier one, using the template below. Keep it under 40 lines.
4. **Reply** with what is left, the next step, and the files you changed. Leave committing to the user.

The project files are the only place to save this, because private memory is invisible to other tools and people. Leave out passwords, keys and tokens: name where they are kept instead.

```markdown
# Handoff, <date>

**Goal:** <one sentence>
**Next step:** <one action, with the file and the command that proves it worked>

## Done
- <item> (<how you confirmed it>)

## Not done
- <item>: <what is missing or failing, with the error>

## Decisions to keep
- <decision or limit, with the user's exact numbers and wording, and why>

## Tried and dropped
- <approach>: <why>

## State
- Tests: <command and result>
- Uncommitted: <files, or none>
```

Write "None" under a heading that has nothing. Take decisions and dropped approaches from this conversation as well as the files, because the conversation will be gone.

## Resume

1. Read `HANDOFF.md` and the plan files it mentions.
2. Run the tests and `git status`, and compare them with the handoff. If they differ, say how, and trust what you just saw.
3. Reply with what is left and the next step. Start on it if the user asked you to continue; otherwise wait.
4. When everything is done, tick the last items and tell the user `HANDOFF.md` can be deleted.
