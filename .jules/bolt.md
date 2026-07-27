## 2024-07-27 - [TensorFlow.js Memory Management in Waste Segregation AI]
**Learning:** In the TensorFlow.js frontend, explicit memory management is strictly required to prevent catastrophic WebGL memory leaks during continuous webcam scanning. Every `model.predict()` call and the associated preprocessing tensors must be manually cleaned up.
**Action:** Always wrap tensor preprocessing steps in `tf.tidy()` and manually call `.dispose()` on tensors returned by models when working on the frontend AI component.
