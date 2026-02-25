// models/category.js
const mongoose = require('mongoose');
const Schema = mongoose.Schema;

// Define the Category schema
const CategorySchema = new Schema({
  name: {
    type: String,
    required: [true, 'Name is required'],  // Ensure a name is provided
    unique: true  // Ensure category names are unique
  },
  promoted: {
    type: Boolean,
    default: false
  }
}, { timestamps: true });  // Automatically track createdAt and updatedAt

module.exports = mongoose.model('Category', CategorySchema);
