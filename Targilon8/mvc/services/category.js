// services/category.js
const Category = require('../models/category');

// Create a new category
const createCategory = async (name, promoted) => {
  try {
    const category = new Category({ name, promoted });
    await category.save();
    return category;
  } catch (error) {
    throw new Error(error.message);
  }
};

// Get all categories
const getCategories = async () => {
  try {
    const categories = await Category.find();
    return categories;
  } catch (error) {
    throw new Error(error.message);
  }
};

// Get a category by ID
const getCategoryById = async (id) => {
  try {
    const category = await Category.findById(id);
    if (!category) {
      throw new Error('Category not found');
    }
    return category;
  } catch (error) {
    throw new Error(error.message);
  }
};

// Update a category by ID
const updateCategory = async (id, name, promoted) => {
  try {
    const category = await Category.findByIdAndUpdate(
      id,
      { name, promoted },
      { new: true }
    );
    if (!category) {
      throw new Error('Category not found');
    }
    return category;
  } catch (error) {
    throw new Error(error.message);
  }
};

// Delete a category by ID
const deleteCategory = async (id) => {
  try {
    const category = await Category.findByIdAndDelete(id);
    if (!category) {
      throw new Error('Category not found');
    }
    return category;
  } catch (error) {
    throw new Error(error.message);
  }
};

module.exports = {
  createCategory,
  getCategories,
  getCategoryById,
  updateCategory,
  deleteCategory
};
