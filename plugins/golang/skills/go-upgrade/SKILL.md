---
name: go-upgrade
description: Use before moving a project to a newer Go such as 1.25, 1.26 or 1.27, changing the go line in go.mod, running go fix, or writing code for current Go, and when behavior, speed, TLS or JSON changed after an upgrade.
---

# Upgrade Go

Checked against the official release notes in January 2027. The newest version is 1.27 (August 2026). Only the two newest versions get security fixes, so 1.25 and older do not.

## Order

1. Read the `go` and `toolchain` lines in `go.mod`, any `godebug` lines, and the Go version in CI, Dockerfile and linters. They must all change together.
2. **Two separate steps, two commits.** First build with the new toolchain and keep the old `go` line: most behavior changes stay off. Then raise the `go` line, which turns them on.
3. `go vet ./... && go test -race ./...` after each step.
4. `go run golang.org/x/vuln/cmd/govulncheck@latest ./...`
5. `go fix ./...` in its own commit, starting from a clean tree. Read the whole diff. Skip generated files.

## What changes behavior

| From | Change | Check |
| --- | --- | --- |
| 1.27 | `encoding/json` runs on the new implementation. Results stay the same, **error texts may differ** | Tests and code that compare JSON error text. Going back: `GOEXPERIMENT=nojsonv2`, for now |
| 1.27 | Old switches are gone: `asynctimerchan`, `tlsrsakex`, `tls3des`, `tls10server`, `x509keypairleaf`, `gotypesalias` | `godebug` lines or `//go:debug` with old values now **fail the build**. Old TLS clients lose access |
| 1.27 | Stack traces include goroutine labels | Labels holding personal data or secrets |
| 1.27 | `go vet` reports `%w` with a pointer to an error type | Usually a real bug in `errors.Is` |
| 1.26 | `ServeMux` slash redirects are 307, not 301 | Clients and tests expecting 301 |
| 1.26 | `ReverseProxy.Director` is deprecated because clients can remove the headers it adds | Use `Rewrite` |
| 1.25 | On Linux, `GOMAXPROCS` follows the container's CPU **limit** | Remove `automaxprocs`. A value set by hand turns this off |
| 1.25 | A delayed nil check was fixed | Code that uses a result **before** checking `err` now panics, as it should |

`encoding/json/v2` is a separate package. Moving to it is a choice, not part of the upgrade: it rejects duplicate names and invalid UTF-8, and has other different defaults.

## Current ways to write it

| Instead of | Write | From |
| --- | --- | --- |
| `errors.As(err, &target)` | `errors.AsType[*MyErr](err)` | 1.26 |
| A helper that returns a pointer to a value | `new(30)` | 1.26 |
| `wg.Add(1); go func() { defer wg.Done() … }()` | `wg.Go(func() { … })` | 1.25 |
| `time.Sleep` in concurrent tests | `testing/synctest` | 1.25 |
| `for i := 0; i < b.N; i++` | `for b.Loop()` | 1.24 |
| `tools.go` | `go get -tool`, then `go tool name` | 1.24 |
| A UUID dependency | the `uuid` package | 1.27 |

**Use only what the `go` line allows.** In 1.27, `go test` reports newer functions than it permits. A library should keep the oldest version its users need.

## Before you finish

Report the versions before and after, which commands ran, each table row that applied, and any `GODEBUG` you left in place with the date it can go.
