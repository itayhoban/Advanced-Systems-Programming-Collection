// routes/category.js
const express = require('express');
const router = express.Router();
const categoryController = require('../controllers/categoryController');

// CRUD routes for categories
router.route('/')
  .get(categoryController.getCategories)  // Get all categories
  .post(categoryController.createCategory);  // Create a new category

router.route('/:id')
  .get(categoryController.getCategoryById)  // Get a specific category by ID
  .patch(categoryController.updateCategory)  // Update a category by ID
  .delete(categoryController.deleteCategory);  // Delete a category by ID

module.exports = router;
