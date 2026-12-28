# Static HTTP Server in C

A minimal, dependency free HTTP/1.0 static file server written in C.
It listens on port `8080` and serves files from the directory it is run from.
No external libraries, just the standard POSIX socket API.

---

## Features

- Serves static files over HTTP/1.0
- Automatic `Content-Type` detection based on file extension
- Directory traversal protection (rejects paths containing `..`)
- Serves `index.html` by default when requesting `/`
- Graceful handling of partial reads/writes (`write_all`)
- `SO_REUSEADDR` enabled so the port can be rebound quickly after a restart
- Rejects non-regular files (directories, devices, etc.) with `404`

---

## Prerequisites

- A POSIX compatible system (Linux, macOS, OpenBSD, FreeBSD)
- A C compiler (`gcc` or `clang`)

---

## Installation

### 1. Clone the repository

```bash
git clone https://github.com/ZeljkoRasovic/web_server.git
```

### 2. Enter the directory

```bash
cd web_server
```

### 3. Compile

```bash
gcc -Wall -Wextra -O2 -o web_server web_server.c
```

### 4. Run

```bash
./web_server
```

You should see:

```
listening on port 8080
```

---

## Usage

1. Put the files you want to serve in the **same directory** the binary is run from (the server serves files relative to its working directory, not to the binary's location):

2. Open a browser or use `curl`:

```bash
curl http://localhost:8080/index.html
```

Or visit `http://localhost:8080/index.html` in a browser.

3. The server logs each request method and path to stdout:

   ```
   client file descriptor 4
   Method: GET
   Path: /index.html
   ```

4. Stop the server with `Ctrl+C`.

---

## Security Notes

This is a **learning/demo server**, not a production web server.
Before exposing it beyond `localhost`, consider:

- **No TLS** - traffic is plaintext HTTP.
- **No request size limits beyond the 4 KB buffer** - a malicious client sending a longer request will have it truncated (which is safe, but not graceful).
- **No timeouts** - a slow client blocks the entire server because the accept loop is single-threaded.
- **No concurrency** - one request is handled at a time. Use `fork`, threads, or `select`/`poll` for real workloads.
- **Path checks are string-based** - `strstr(path,"..")` blocks traversal, but a more robust approach would resolve the real path with `realpath()` and verify it stays within a web root.
- **Only HTTP/1.0** - no keep-alive, chunked encoding, or pipelining.
- **No access control** - anyone who can reach port `8080` can read any regular file in the server's working directory (and, due to relative path resolution, its subdirectories).

---

## Limitations

- Serves files only from the current working directory
- No `POST`/`PUT`/`DELETE` support, any method is treated like `GET`
- No directory listings (directories return `404`)
- No compression, caching headers, or `ETag`/`Last-Modified`
- Single threaded, handles one client at a time

---
