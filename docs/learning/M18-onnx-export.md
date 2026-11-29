# M18 — ONNX model export

**Status:** Not started
**Estimated duration:** 1–2 days

## Learning topics
Prerequisite: M17.

### Before implementation
- Training vs. inference; model serialization.
- ONNX basics: computation graphs, named inputs and outputs, tensor shapes, data types (for example `float32`).
- Converting a scikit-learn model or pipeline to ONNX with a compatible converter. Check the version compatibility of the converter, ONNX and ONNX Runtime when the milestone starts.
- Validating a converted model with ONNX Runtime in Python; numeric tolerance.
- Feature-ordering contracts, preprocessing consistency, model versioning.

### During implementation
- Inspecting a model's input/output names and shapes, and the output format of classifiers (labels and probabilities).

## Implementation task
Export the supported Python model, including the required preprocessing where supported, to ONNX using
compatible tools. Compare its outputs with the original Python model on a small fixed fixture.

## Acceptance criteria
- [ ] A reproducible script with pinned tool versions produces the ONNX model.
- [ ] Documented: input name, shape, data type, feature order, outputs, decision threshold and model version.
- [ ] On the fixed fixture, ONNX probabilities match the original model within a recorded tolerance, and the predicted labels are identical.
- [ ] Model metadata and export instructions are committed; a policy for storing the model binary is recorded.

## Learning resources
<!-- Added by the developer. -->

## Personal notes
<!-- Added by the developer. -->
