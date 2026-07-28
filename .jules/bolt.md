## 2024-05-20 - [TensorFlow.js WebGL Memory Management]
**Learning:** In a long-running TensorFlow.js frontend, explicit memory management is critical. Failing to dispose of tensors created during preprocessing and model inference causes severe WebGL memory leaks, which will eventually crash the browser tab. The garbage collector does not automatically clean up WebGL backend memory.
**Action:** Always wrap tensor preprocessing steps in `tf.tidy()` and manually call `.dispose()` on any tensors explicitly retained or returned by models (e.g. `predictionTensor.dispose()`).
