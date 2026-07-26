## 2024-07-26 - TensorFlow.js WebGL Memory Management
**Learning:** TensorFlow.js WebGL backend does not automatically garbage collect intermediate tensors or tensors returned by `model.predict()`, leading to critical memory leaks in the browser if not explicitly managed.
**Action:** Always wrap image preprocessing operations in `tf.tidy()` to clean up intermediate tensors, and ensure that both the input tensor and the raw prediction tensor from `model.predict()` are manually disposed using `.dispose()` after use.
