# M21 — Minimal web dashboard

**Status:** Not started
**Estimated duration:** 1–2 days

## Learning topics
Prerequisite: M20.

### Before implementation
- HTML structure, forms and `<textarea>`; basic CSS.
- JavaScript basics: variables, functions, events, DOM manipulation.
- The Fetch API, Promises and `async`/`await`; sending and receiving JSON.
- Loading and error states in a user interface.
- Cross-site scripting (XSS): rendering untrusted text safely (`textContent` vs. `innerHTML`).
- Same-origin policy and why serving the page from the API server avoids CORS configuration.

### During implementation
- Using the browser developer tools (network tab, console).

## Implementation task
Build a single local web page that accepts sample log text, calls the API, and shows severity counts and alerts.
Use plain HTML, CSS and JavaScript; no React, WebSocket or database. Serve it from the same origin as the API where
practical.

## Acceptance criteria
- [ ] For equivalent input, the page shows the same counts and alert result as the CLI.
- [ ] A loading state is visible while the request is in progress.
- [ ] API errors (including oversized input) are shown as readable messages.
- [ ] Log text containing HTML or `<script>` is displayed as text and never executed.
- [ ] The README contains a reproducible demo procedure.
- [ ] Optional: tag `v0.2.0`.

## Learning resources
<!-- Added by the developer. -->

## Personal notes
<!-- Added by the developer. -->
