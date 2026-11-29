# M26 — React dashboard

**Status:** Not started
**Estimated duration:** 1–2 days

## Learning topics
Prerequisites: M21, M25.

### Before implementation
- Node.js and npm basics: `package.json`, lockfiles, `npm ci`, scripts.
- A frontend build tool such as Vite. Check compatibility when the milestone starts.
- React function components and JSX; props; state with `useState`; effects with `useEffect` for data fetching; event handlers; rendering lists with keys; controlled inputs.
- Loading, error and empty states.
- How React escapes rendered text by default, and the risk of `dangerouslySetInnerHTML`.

### During implementation
- Serving the built static files from the backend (same origin).

## Implementation task
Replace or complement the vanilla dashboard with a small React single-page interface that shows analysis results
and recent history. Reuse the existing API, and prefer a same-origin deployment. No router, Redux, required
TypeScript or elaborate design system.

## Acceptance criteria
- [ ] `npm ci` followed by the documented build command produces the frontend reproducibly from the lockfile.
- [ ] Submitting valid input shows the same results as the CLI, and the history list displays stored summaries.
- [ ] API errors and an empty history are shown as clear states.
- [ ] Log text containing HTML is rendered as text.
- [ ] How to build and serve the frontend is documented.
- [ ] In review, the developer explains component state and the request flow.

## Learning resources
<!-- Added by the developer. -->

## Personal notes
<!-- Added by the developer. -->
