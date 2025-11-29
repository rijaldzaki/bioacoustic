# python3.11
# executed with cron

import http.client
import json
import os
import subprocess
import sys
from datetime import datetime


def load_env(file_path):
    env = {}
    with open(file_path, "r") as file:
        for line in file:
            line = line.strip()
            if not line or line.startswith("#"):
                continue
            key, value = line.strip().split("=", 1)
            key = key.strip()
            value = value.strip()
            if (value.startswith('"') and value.endswith('"')):
                value = value[1:-1]
            if (value.startswith("'") and value.endswith("'")):
                value = value[1:-1]
            env[key] = value
    return env


def recording(title, duration, directory):
    timestamp = int(datetime.now().timestamp())
    timestamp = datetime.now().astimezone().strftime(
        "%Y%m%d-%H%M%S%z")
    filename = f"{timestamp}-{title}.wav"
    filepath = os.path.join(directory, filename)
    abs_filepath = os.path.abspath(filepath)

    cmd = f"arecord -f cd -r 44100 -c 1 -D sysdefault:CARD={env['CARD']} -d \
    {duration} {abs_filepath}"
    print("Recording started")
    record = subprocess.run(cmd, shell=True)
    print("Recording stopped")
    return record


def get_files(directory):
    files = os.listdir(directory)
    return files


def send_post_request(url, endpoint, data):
    conn = http.client.HTTPSConnection(url)
    json_data = json.dumps(data)
    headers = {'Content-type': 'application/json'}

    conn.request('POST', endpoint, body=json_data, headers=headers)
    response = conn.getresponse()
    response_data = response.read().decode()
    conn.close()

    return response.status, response_data


def get_access_token(host, endpoint, api_key):
    body = {"key": api_key}
    code, response = send_post_request(host, endpoint, body)
    if code == 200:
        data = json.loads(response)
        access_token = data["access_token"]
        return access_token


def get_abs_path(file):
    return os.path.abspath(os.path.join(env['RECORDING_DIR'], file))


def get_isotime_from_filename(filename):
    time = "-".join(filename.split("-")[:2])
    rfc3339 = datetime.strptime(time, "%Y%m%d-%H%M%S%z").strftime(
        "%Y-%m-%dT%H:%M:%S%z")
    return rfc3339


def upload_file(host, endpoint, token, file, description=""):
    filepath = get_abs_path(file)
    boundary = "----WebKitFormBoundary7MA4YWxkTrZu0gW"
    with open(filepath, 'rb') as _file:
        file_content = _file.read()
    body = b""

    # File
    body = f"--{boundary}\r\n".encode()
    body += f'Content-Disposition: form-data; name="file"; filename="\
        {file}"\r\n'.encode()
    body += f'Content-Type: application/octet-stream\r\n\r\n'.encode()
    body += file_content + b"\r\n"

    # Title
    body += f"--{boundary}\r\n".encode()
    body += f'Content-Disposition: form-data; name="title"\r\n\r\n'.encode()
    body += env['DEVICE_ID'].encode() + b"\r\n"

    # Description
    if description == "":
        description = file
    body += f"--{boundary}\r\n".encode()
    body += f'Content-Disposition: form-data; name="description"\r\n\r\n'.encode()
    body += description.encode() + b"\r\n"

    # Date
    body += f"--{boundary}\r\n".encode()
    body += f'Content-Disposition: form-data; name="date"\r\n\r\n'.encode()
    body += get_isotime_from_filename(file).encode() + b"\r\n"

    body += f"--{boundary}--\r\n".encode()
    headers = {
        'Content-Type': f'multipart/form-data; boundary={boundary}',
        'Authorization': f'Bearer {token}',
        'Content-Length': str(len(body))
    }
    try:
        conn = http.client.HTTPSConnection(host)
        conn.request("POST", endpoint, body, headers)
        status = conn.getresponse().status
        isSuccess = True if (200 <= status < 300) else False
        print(f"File {file} status: [{status}] ")
    except Exception as e:
        print("Upload failed: ", e)
        isSuccess = False
    finally:
        conn.close()
    return isSuccess


def directory_check(dir):
    if not os.path.exists(dir):
        os.makedirs(dir)


def turnoff(id, duration):
    cmd = f"""mosquitto_pub -h mqtt.covwatch.net -p 1889 -t biokustik/monitoring/{
        id}/cmd/value -m POWER_OFF={duration}"""
    subprocess.run(cmd, shell=True)


if __name__ == "__main__":
    try:
        description = sys.argv[1]
    except:
        description = ""
    time_start = datetime.now().timestamp()
    env = load_env(".env")
    directory_check(env["RECORDING_DIR"])

    recording("test", env["DURATION"], env["RECORDING_DIR"])
    files = sorted(get_files(env["RECORDING_DIR"]), reverse=True)
    token = get_access_token(
        env["HOST"], env["ENDPOINT_LOGIN"], env["API_KEY"])
    print("Uploading files:")
    for file in files:
        # check if file is exist
        if not os.path.exists(get_abs_path(file)):
            continue
        
        success = upload_file(
            env["HOST"], env["ENDPOINT_UPLOAD"], token, file, description)

        if success:
            os.remove(get_abs_path(file))
        else:
            print("Error uploading :", file)
            break   
    time_end = datetime.now().timestamp()
    duration = round(int(env["INTERVAL"]) - 120 - (time_end-time_start))
    turnoff(env["DEVICE_ID"], duration)
