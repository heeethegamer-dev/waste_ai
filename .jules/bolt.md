## 2026-07-31 - [TensorFlow.js WebGL Memory Leaks]
**Learning:** [TensorFlow.js frontend is missing explicit memory management which causes WebGL memory leaks due to un-disposed tensors.]
**Action:** [Wrap the synchronous tensor preprocessing steps in `tf.tidy()` to automatically clean up intermediate tensors. Manually call `.dispose()` on any input or prediction tensors used across async boundaries.]
