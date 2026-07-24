## 2026-07-24 - WebGL Memory Leaks in TensorFlow.js Frontend
**Learning:** TensorFlow.js accumulates unmanaged tensors in the background unless explicitly managed, causing WebGL memory leaks that drastically degrade frontend performance over time, especially in repeated execution paths like scanning loops.
**Action:** Always wrap tensor preprocessing steps in `tf.tidy()` and manually call `.dispose()` on tensors returned by models to ensure timely garbage collection and consistent execution speed.
