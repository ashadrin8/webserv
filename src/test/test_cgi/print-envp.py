import os #standar python module that gives access to process's environment variables

print("Content-Type: text/html")
print()

print("<h1>Environment</h1>")

for key, value in os.environ.items():
    print(f"{key} = {value}")
