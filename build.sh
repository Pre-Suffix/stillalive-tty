#!/bin/bash
echo "Downloading Still Alive from Youtube using YT-DLP (may not work)."
yt-dlp -f ba --audio-format mp3 -o stillali.mp3 https://www.youtube.com/watch?v=SXRteMSSZ14
echo "Building source file to stillali"
g++ ./src/stillalive.cpp -Os -s -o ./stillali
