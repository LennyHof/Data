<!--
Sync Impact Report
Version change: 1.0.0 → 1.1.0 (materially expanded guidance under Simplicity and Traceability)
Modified principles: V. Simplicity and Traceability (added code-comment writing requirements)
Added sections: none
Removed sections: none
Follow-up TODOs: confirm the original ratification date
-->
# Data Constitution

## Core Principles

### I. Data Integrity First
Every data change MUST preserve defined schemas, types, constraints, and documented semantics.
Transformations MUST reject or explicitly report invalid input rather than silently corrupting or
discarding it. This keeps downstream results trustworthy.

### II. Reproducible Workflows
Data processing and analysis MUST be repeatable from recorded inputs, configuration, and
documented steps. Any nondeterministic behavior or external dependency that can affect results
MUST be identified. Reproducibility makes results verifiable and facilitates diagnosis.

### III. Validation Before Delivery
Changes that affect data, transformations, or outputs MUST include proportionate automated checks.
Checks MUST cover relevant boundary cases and verify expected output shape and integrity.
Validation catches regressions before they affect consumers.

### IV. Privacy and Least Privilege
Data access MUST be limited to the minimum necessary for the task. Sensitive data MUST NOT be
exposed in logs, examples, tests, or committed artifacts unless explicitly authorized and protected
by applicable policy. These controls reduce avoidable privacy and security risk.

### V. Simplicity and Traceability
Implementations MUST use the simplest approach that meets documented requirements. Material
decisions, assumptions, and data lineage MUST be recorded where needed to understand and verify
results. Code comments MUST follow ASD-STE100 Simplified Technical English, where applicable, and
Zinsser's principles of clear, concise writing. Use short sentences, common words, active voice, and
one idea per sentence. Write instructions in the imperative. Comments MUST explain intent or
non-obvious constraints, not repeat what the code does. Avoid filler and ambiguity. Simplicity limits
maintenance cost; traceability supports review and accountability.

## Data and Security Constraints

Data sources, formats, assumptions, and destination expectations MUST be documented when they are
not self-evident. Secrets and credentials MUST be kept out of source control. Access controls,
retention, and handling of sensitive data MUST follow the applicable project and legal requirements.
Where requirements are unknown, work MUST avoid increasing exposure and MUST record the gap for
resolution.

## Development Workflow

Work MUST begin with clear requirements and acceptance criteria proportionate to its risk. Changes
MUST be reviewed against this Constitution and validated with relevant automated checks before
delivery. Reviews MUST consider data integrity, privacy, reproducibility, and failure handling.
Exceptions MUST be documented with their rationale, scope, and an owner for resolution.

## Governance

This Constitution governs project work. Amendments MUST be proposed as changes to this document,
reviewed for impact on existing work, and approved by the project maintainers before adoption.
Each amendment MUST update the version, amendment date, and Sync Impact Report; the report is
temporary review material and MUST be removed before the amended document is committed.

Versioning follows semantic versioning: MAJOR for incompatible changes to principles or governance,
MINOR for new principles, sections, or materially expanded requirements, and PATCH for clarifications
or non-semantic corrections. Contributors and reviewers MUST check changes for compliance with the
Constitution. Any justified exception MUST be documented as described in Development Workflow.

**Version**: 1.1.0 | **Ratified**: TODO(RATIFICATION_DATE): original adoption date unknown | **Last Amended**: 2026-10-20
