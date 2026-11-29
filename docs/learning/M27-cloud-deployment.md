# M27 — Cloud deployment and delivery

**Status:** Not started
**Estimated duration:** 1–2 days (split into "packaging", "access control" and "deployment" if needed)

## Learning topics
Prerequisites: M14, M15, M25, M26.

### Before implementation
- Cloud compute and container-hosting options for a single instance; comparing costs and free tiers. Select one provider when the milestone starts.
- Basic networking: ports, DNS, firewall rules; HTTPS/TLS certificates.
- Environment configuration and secrets management, keeping secrets out of Git and images.
- Persistent storage for a single-instance SQLite database.
- Access control for a private demo.
- Container registries and versioned image tags.
- Health checks and deployment logs.
- Release and rollback basics.
- Billing alerts and teardown.

### During implementation
- Reusing the CI workflow to build, test and publish a versioned artifact.

## Implementation task
After verifying costs and compatibility, select one suitable cloud provider or service. Deploy the existing
backend container and the built React UI to a single instance with persistent SQLite storage. Deploy manually, or
with an explicitly approved protected workflow. Keep the analysis and history endpoints private or behind
verified access control; no public, writable, unauthenticated API. No Kubernetes, microservices or managed databases.

## Acceptance criteria
- [ ] A permitted user reaches the deployed demo over HTTPS; an unauthenticated request to a protected endpoint is rejected.
- [ ] Health checks and a sample analysis succeed on the deployment.
- [ ] Stored history survives a container or instance restart.
- [ ] No secrets in Git or in the image (verified); logs do not contain raw input.
- [ ] Deployment, rollback, expected costs, billing alerts and teardown are documented. A rollback to the previous version has been performed once.
- [ ] Billable resources are stopped or removed when no longer needed.

## Learning resources
<!-- Added by the developer. -->

## Personal notes
<!-- Added by the developer. -->
