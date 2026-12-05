## 2024-05-24 - Prevent TFJS GPU Memory Leaks
**Learning:** TensorFlow.js requires explicit memory management. Intermediate tensors created during preprocessing (e.g., resizing, normalizing) will cause GPU memory leaks if not disposed, eventually crashing the browser.
**Action:** Always wrap synchronous tensor operations in `tf.tidy()` and explicitly call `.dispose()` on any returned tensors that are no longer needed after extracting their data. Keep asynchronous calls (like `.data()`) outside of `tf.tidy()`.
