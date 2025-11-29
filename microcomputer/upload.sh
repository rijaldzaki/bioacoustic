#!/bin/bash

# Usage: ./upload file.mp3 title description

if [ -f .env]; then
    source .env
else
    echo ".env file not found!"
    exit 1
fi

file=$1
title=$2
description=$3

api_key=$API_KEY_LOCAL
server=http://localhost:3000
loginURL=$server/auth/key
uploadURL=$server/audio

echo "Uploading $file to $uploadURL"

echo "Getting access token"
access_token=$(curl -s -X POST -H "Content-Type: application/json" -d '{"key": "'$api_key'"}' $loginURL | jq -r '.access_token')

echo "Uploading file"
resp=$(curl --location "${uploadURL}" \
--header "Authorization: Bearer ${access_token}" \
--form "file=@\"${file}\"" \
--form "title=\"${title}\"" \
--form "description=\"${description}\"")
echo "Upload success"
