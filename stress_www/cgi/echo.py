import os
import sys

length = int(os.environ.get("CONTENT_LENGTH") or "0")
body = sys.stdin.buffer.read(length)

print("Content-Type: text/plain\r\n\r\n", end="")
print("Method:", os.environ.get("REQUEST_METHOD"))
print("Query:", os.environ.get("QUERY_STRING"))
print("Body length:", len(body))
print("Working directory:", os.getcwd())