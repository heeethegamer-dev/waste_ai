## 2024-07-22 - [TensorFlow.js WebGL Memory Leak]
**Learning:** In a plain HTML/JS TensorFlow.js frontend, JS garbage collection does not free GPU/WebGL memory for Tensors. The `model.predict()` output and intermediate preprocessing tensors will indefinitely leak WebGL memory unless explicitly wrapped in `tf.tidy()` or `.dispose()` is manually called.
**Action:** Always wrap `tf.browser.fromPixels` preprocessing steps in `tf.tidy()` and explicitly call `.dispose()` on any Tensors returned by models before the function scope ends.
