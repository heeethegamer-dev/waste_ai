import tensorflow as tf
from tensorflow.keras.applications import MobileNetV2
from tensorflow.keras.layers import Dense, GlobalAveragePooling2D
from tensorflow.keras.models import Model

# 1. Define your exact folder paths
train_dir = r"C:\Wet and Dry Waste\DATASET\TRAIN"
test_dir = r"C:\Wet and Dry Waste\DATASET\TEST"

print("Loading dataset...")

# 2. Load the images directly from the folders
# MobileNetV2 works best with 224x224 square images
train_data = tf.keras.utils.image_dataset_from_directory(
    train_dir,
    image_size=(224, 224),
    batch_size=32,
    label_mode='categorical'
)

test_data = tf.keras.utils.image_dataset_from_directory(
    test_dir,
    image_size=(224, 224),
    batch_size=32,
    label_mode='categorical'
)

# 3. Build the AI Model
print("Building the model...")
# We use MobileNetV2 as our base because it is lightweight and perfect for phones
base_model = MobileNetV2(weights='imagenet', include_top=False, input_shape=(224, 224, 3))
base_model.trainable = False  # Freeze it so we don't erase its pre-existing knowledge

# Add our custom layers on top to output exactly 2 categories (O and R)
x = base_model.output
x = GlobalAveragePooling2D()(x)
x = Dense(128, activation='relu')(x)
predictions = Dense(2, activation='softmax')(x) 

# Combine it all together
model = Model(inputs=base_model.input, outputs=predictions)

# 4. Compile the model
model.compile(optimizer='adam', loss='categorical_crossentropy', metrics=['accuracy'])

# 5. Train the AI on your 20,000 photos
print("Starting training! This might take a bit...")
# epochs=5 means it will loop through your dataset 5 times to learn
history = model.fit(train_data, validation_data=test_data, epochs=5)

# 6. Save the finished brain
model.save("waste_model.h5")
print("Done! Model saved successfully as waste_model.h5")