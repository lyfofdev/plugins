---
name: react-forms
description: Use before writing or changing any form in React, including submit, validation, saving and error states, and when fixing double submits, lost input, useActionState, useFormStatus or useOptimistic.
---

# React forms

Check `react` in `package.json`, and use the project's form library if it has one.

| React | Use |
| --- | --- |
| 18 and earlier | `onSubmit` with `event.preventDefault()` and your own pending and error state |
| 19 | `<form action={fn}>` with `useActionState` for result and pending, or keep the `onSubmit` the project already uses |

## Every form

- **One submit at a time.** Disable the button while saving, and have the server ignore a repeat of anything that must not happen twice, such as a payment.
- **Keep what the person typed when saving fails.** React 19 resets uncontrolled fields whenever an action finishes without throwing, even if it returned an error message. Return the submitted values and use them as `defaultValue`, or use controlled inputs.
- **Show the error next to the field,** joined with `aria-describedby` and `aria-invalid`. Say how to fix it. Move focus to the first problem.
- **Validate on the server too.** Checks in the browser are only a convenience.
- Give each input a `<label>`, a `name`, and the right `type` and `autoComplete`.
- To edit another record, give the form `key={record.id}` so it starts fresh.

## React 19 details

- `const [state, action, pending] = useActionState(fn, initial)`, and `fn` receives `(previousState, formData)`.
- `useFormStatus` comes from `react-dom` and works only in a component **inside** the `<form>`.
- `useOptimistic` goes back to the real value when the action ends, so update the real value as part of the action.

## Before you finish

Try a double click on submit, a failed save, and an empty or invalid field. After the failure, the typed text must still be there.
