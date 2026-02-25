const express = require('express');
const fs = require('fs');
const path = require('path');

const app = express();
app.listen(3000, () => {
    console.log('Server is running on http://localhost:3000');
});

// Serve static files from the "public" directory
app.use(express.static('public'));

// Video streaming endpoint with quality parameter
app.get('/video/:quality', (req, res) => {
    const quality = req.params.quality;
    const videoPath = path.join(__dirname, 'public', `video_${quality}.mp4`);
    
    // Check if the file exists
    if (!fs.existsSync(videoPath)) {
        res.status(404).send('Video file not found');
        return;
    }

    const videoSize = fs.statSync(videoPath).size;
    const range = req.headers.range;

    if (!range) {
        res.status(416).send('Requires Range header');
        return;
    }

    const parts = range.replace(/bytes=/, '').split('-');
    const start = parseInt(parts[0], 10);
    const end = parts[1] ? parseInt(parts[1], 10) : Math.min(start + 10 ** 6, videoSize - 1);

    const chunkSize = end - start + 1;
    const videoStream = fs.createReadStream(videoPath, { start, end });

    const headers = {
        'Content-Range': `bytes ${start}-${end}/${videoSize}`,
        'Accept-Ranges': 'bytes',
        'Content-Length': chunkSize,
        'Content-Type': 'video/mp4',
    };

    res.writeHead(206, headers);
    videoStream.pipe(res);
});
