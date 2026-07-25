## 2024-07-25 - TensorFlow.js WebGL Memory Leaks in Video Processing
**Learning:** In the TensorFlow.js frontend, explicit memory management is required to prevent WebGL memory leaks, especially when repeatedly processing video frames. Failing to manually dispose of tensors or wrap preprocessing in `tf.tidy()` causes rapid memory exhaustion.
**Action:** Always wrap tensor preprocessing steps in `tf.tidy()` and manually call `.dispose()` on tensors returned by models that cannot be wrapped in `tf.tidy()` (like async model predictions).
