
#!/bin/bash

BASE_URL="http://localhost:8080"
DIR="./public/upload_test"

echo "=== Webserv upload/delete tests ==="

# 1. POST: create a new file
echo
echo "[1] Creating a file..."

STATUS=$(curl -s -o /dev/null -w "%{http_code}" \
    -X POST "$BASE_URL/files/script_created.txt" \
    -d "Hello from my test script!")

echo "HTTP status: $STATUS"

if [ "$STATUS" = "201" ] && [ -f "$DIR/script_created.txt" ]; then
    echo "PASS: File created!"
    cat "$DIR/script_created.txt"
else
    echo "FAIL: File wasn't created as expected."
fi

# 2. DELETE: create a test file and delete it
echo
echo "[2] Deleting a file..."

printf "Please delete me!" > "$DIR/delete_me.txt"

STATUS=$(curl -s -o /dev/null -w "%{http_code}" \
    -X DELETE "$BASE_URL/delete/delete_me.txt")

echo "HTTP status: $STATUS"

if { [ "$STATUS" = "200" ] || [ "$STATUS" = "204" ]; } \
    && [ ! -f "$DIR/delete_me.txt" ]; then
    echo "PASS: File deleted!"
else
    echo "FAIL: File wasn't deleted as expected."
fi

# 3. FUNKY: try to overwrite the file we just created
echo
echo "[3] Trying to overwrite an existing file..."

STATUS=$(curl -s -o /dev/null -w "%{http_code}" \
    -X POST "$BASE_URL/files/script_created.txt" \
    -d "I am trying to overwrite you!")

echo "HTTP status: $STATUS"

CONTENT=$(cat "$DIR/script_created.txt")

if [ "$STATUS" = "403" ] && \
   [ "$CONTENT" = "Hello from my test script!" ]; then
    echo "PASS: Overwrite rejected, original content preserved!"
else
    echo "FAIL: Unexpected overwrite behaviour."
    echo "Current content: $CONTENT"
fi

echo
echo "=== Tests finished ==="
