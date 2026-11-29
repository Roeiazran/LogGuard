# M16 — Python and log data preparation

**Status:** Not started
**Estimated duration:** 1–2 days (split dataset adaptation into its own step if needed)

## Learning topics
Prerequisite: M10.

### Before implementation
- Python basics: functions, lists, dictionaries, modules, running scripts.
- Virtual environments (`venv`); dependency files with pinned versions.
- Reading and writing CSV; basic pandas (`read_csv`, selecting and filtering columns, `groupby`).
- Labeled data: features vs. labels; feature vectors; fixed-count windows of log events; defining a window's label.
- Data leakage and target leakage; chronological train/validation/test splits; fitting any preprocessing on the training data only.
- Dataset provenance and licensing.

### During implementation
- The chosen dataset's format (for example BGL), verified from its official source; writing a small adapter.
- Making scripts reproducible (fixed inputs, deterministic output order, fixed seeds where relevant); keeping large data out of Git.

## Implementation task
Use a small documented labeled log dataset or subset, after verifying its format and license. Define one simple,
versioned numerical feature schema, for example based on severity counts. Isolate labels from inference
features, and create reproducible chronological splits. Establish a feature contract that C++ inference can use
later. Do not implement complex template mining.

## Acceptance criteria
- [ ] Dataset source, version or checksum, and license are recorded.
- [ ] One documented command regenerates features, labels and splits from the raw data. Running it twice gives identical outputs (compared by hash).
- [ ] The feature schema documents its version, feature order, window size and label rule.
- [ ] A check confirms that no label or label-derived column is included in the features.
- [ ] A check confirms that the splits are chronological and disjoint.
- [ ] Raw and large data files are excluded from Git; Python and package versions are pinned.

## Learning resources
<!-- Added by the developer. -->

## Personal notes
<!-- Added by the developer. -->
