import sys
import os

print("Content-Type: text/plain\r\n")
print()
# print("cwd:", os.getcwd())
# print("files here:", os.listdir("."))
try:
    with open("to-read.txt") as f:
        print(f.read())
except FileNotFoundError:
    print("FAILED: could not find to-read.txt via relative path")