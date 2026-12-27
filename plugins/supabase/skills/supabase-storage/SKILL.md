---
name: supabase-storage
description: Use before uploading, downloading or serving files with Supabase Storage or writing storage policies, and when choosing public or private buckets or fixing upload errors.
---

# Supabase Storage

| Bucket | Who can read a file |
| --- | --- |
| Public | **Anyone with the link,** whatever your policies say |
| Private | People a policy allows, or anyone holding a signed link until it expires |

Use a private bucket for anything personal, with `createSignedUrl(path, seconds)` to show it.

Start each path with the owner's id, `<user id>/<file>`, and check that folder in policies on `storage.objects`:

```sql
create policy "own files" on storage.objects for all to authenticated
  using (bucket_id = 'documents' and (storage.foldername(name))[1] = (select auth.uid())::text)
  with check (bucket_id = 'documents' and (storage.foldername(name))[1] = (select auth.uid())::text);
```

- Always include `bucket_id`, or the policy applies to every bucket.
- Replacing a file with `upsert: true` needs insert, select and update.
- For files shared by a team, use the team's id as the folder and check membership.
- Set the size limit and allowed types **on the bucket**. Checks in the browser can be skipped. SVG and HTML files can carry scripts, so leave them out of public buckets.
- Delete files through the Storage API. Deleting rows from `storage.objects` with SQL leaves the files behind.
- When someone replaces a public file, the old one can stay cached. Use a new file name for each version.
- Save the path in your tables, not a full link.
- For large files, use resumable uploads. For uploads through your server, `createSignedUploadUrl` avoids sending the file through it.

For a feature you are unsure of, read the current page: add `.md` to any `https://supabase.com/docs/…` address.

## Before you finish

As a second user and signed out, try to read, replace and delete the first user's file. Create buckets and policies in a migration, so each environment gets them.
