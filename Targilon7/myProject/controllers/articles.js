const articles = require('../models/articles');

const getArticle = (req, res) => {
    const id = req.params.id;
    const article = articles.getArticle(id);
    res.render('article', { foo: article });
};

module.exports = { getArticle };
