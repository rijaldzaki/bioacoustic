#!/bin/bash
# Usage: ./upload file.mp3 title description
#server=http://localhost:3000
#read -p "Enter the duration of record: " duration
#read -p "Enter the file name to save the record: " file
#echo "Duration is set to : $duration, sec"
#echo "File Name is set to: $file"
#api_key=clsbhzo8b0001ev7is66qb483:43993eaa728f38a1ad027a74d03f53eed268552197cec6cd79cab92e0eaef4cd
#read -p "Enter the title of file to save to database: " title
#read -p "Enter the description of file: " description

if [ -f .env]; then
    source .env
else
    echo ".env file not found!"
    exit 1
fi

file=$1
title=$2
description=$3
duration=$4

api_key=$API_KEY
server=https://biokustik.covwatch.net/api
loginURL=$server/auth/key
uploadURL=$server/audio

arecord -d $duration -f U8 $file
echo "Uploading $file to $uploadURL"

echo "Getting access token"
access_token=$(curl -s -XI_KEY
file=$1
title=$2
description=$3
duration=$4 POST -H "Content-Type: application/json" -d '{"key": "'$api_key'"}' $loginURL | jq -r '.access_token')

echo "Uploading file"
resp=$(curl --location "${uploadURL}" \
--header "Authorization: Bearer ${access_token}" \
--form "file=@\"${file}\"" \
--form "title=\"${title}\"" \
--form "description=\"${description}\"")
echo "Upload success"