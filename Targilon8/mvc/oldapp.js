const express = require('express');
const bodyParser = require('body-parser');
const cors = require('cors');
const mongoose = require('mongoose');
const articles = require('./routes/article');
require('custom-env').env(process.env.NODE_ENV, './config');
mongoose.connect(process.env.CONNECTION_STRING, { useNewUrlParser: true, useUnifiedTopology: true })
    .then(() => {
        console.log('MongoDB connected successfully');
    })
    .catch((err) => {
        console.error('MongoDB connection error:', err);
    });

        var app = express();
        app.use(cors());
        app.use(bodyParser.urlencoded({extended : true}));
        app.use(express.json());
        app.use('/articles', articles);
        app.listen(process.env.PORT, () => {
            console.log(`Server running on port ${process.env.PORT}`);
        });

        process.on('uncaughtException', (err) => {
            console.error('Uncaught Exception:', err);
        });
        
        process.on('unhandledRejection', (err) => {
            console.error('Unhandled Rejection:', err);
        });
        