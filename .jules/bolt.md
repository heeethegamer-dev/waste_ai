## 2024-05-15 - WebGL Memory Leaks with TFJS
**Learning:** TensorFlow.js in a browser environment requires aggressive manual memory management, particularly when processing frames continuously. Intermediate tensors created during preprocessing (e.g., resizing, casting) will leak GPU memory unless wrapped in `tf.tidy()`, and returned tensors (like predictions) must be explicitly disposed of using `.dispose()`.
**Action:** Always wrap tensor creation pipelines in `tf.tidy()` and explicitly call `.dispose()` on any tensor variables held in scope after their data has been extracted.
