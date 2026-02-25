const express = require('express');
const jwt = require('jsonwebtoken');
const app = express();

app.use(express.json()); // Parse JSON request bodies
app.use(express.static('public')); // Serve static files in the 'public' folder

const key = "Some super secret key shhhhhhhhhhhhhhhhh!!!!!";

// Route to return secret data
const index = (req, res) => {
  res.json({ data: 'secret data' });
};

// Middleware to check if the user is logged in
const isLoggedIn = (req, res, next) => {
  if (req.headers.authorization) {
    const token = req.headers.authorization.split(" ")[1];
    try {
      const data = jwt.verify(token, key);
      console.log('The logged-in user is: ' + data.username);
      return next();
    } catch (err) {
      return res.status(401).send("Invalid Token");
    }
  } else {
    return res.status(403).send('Token required');
  }
};

// Route to handle login
const processLogin = (req, res) => {
  if (req.body.username === 'guest' && req.body.password === '123456') {
    const data = { username: req.body.username };
    const token = jwt.sign(data, key);
    res.status(201).json({ token });
  } else {
    res.status(404).send('Invalid username and/or password');
  }
};

// Define routes
app.post('/login', processLogin); // Login route
app.get('/', isLoggedIn, index); // Secret data route

// Start the server
app.listen(89, () => {
  console.log('Server is running on http://localhost:89');
});
