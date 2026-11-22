#!/bin/bash

echo "Testing first Python CGI:"
curl -i http://localhost:8080/first.py

echo ""
echo "Testing second Python CGI:"
curl -i -X POST \
    -d "choice=alligator" \
    http://localhost:8080/second.py

	echo ""
echo "Testing third Python CGI:"
curl -i -X POST \
    -d "mimimi" \
    http://localhost:8080/third.py

	echo ""
echo "Testing fourth Python CGI:"
curl -v -i -X POST \
    -d "mimimi" \
    http://localhost:8080/fourth.py