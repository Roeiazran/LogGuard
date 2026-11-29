# M17 — Machine learning baseline

**Status:** Not started
**Estimated duration:** 1–2 days

## Learning topics
Prerequisite: M16.

### Before implementation
- Supervised binary classification; feature/label separation; rule-based baselines.
- Logistic regression: the linear decision function, probability output, decision threshold.
- Precision, recall, F1, confusion matrix; class imbalance and why accuracy can mislead.
- Threshold selection on the validation set; evaluating the test set once, with frozen choices.
- scikit-learn: `fit`, `predict`, `predict_proba`; `Pipeline` with preprocessing fitted on training data only; `random_state` for reproducibility.

### During implementation
- Documenting limitations and negative results honestly.

## Implementation task
Train one simple classifier in Python and compare it with a rule baseline, on the same data and label
definition. Choose preprocessing, model settings and thresholds using training and validation data only. Then
evaluate the frozen choices on the held-out test data. Record metrics and limitations. The ML model does not
need to outperform the rule.

## Acceptance criteria
- [ ] One documented command trains and evaluates the model, and rerunning it reproduces the same metrics.
- [ ] The rule baseline and the classifier are evaluated on the same test set with the same label definition.
- [ ] Every model and threshold choice is made using only training and validation data; the test set is evaluated once afterwards (documented).
- [ ] Validation and test precision, recall, F1 and confusion matrices are recorded for both detectors, together with the class balance.
- [ ] Limitations are recorded.
- [ ] In review, the developer explains false positives and false negatives in this context, and the measured results.

## Learning resources
<!-- Added by the developer. -->

## Personal notes
<!-- Added by the developer. -->
