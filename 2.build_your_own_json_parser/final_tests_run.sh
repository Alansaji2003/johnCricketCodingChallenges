#!/bin/bash

EXEC="./out/jsonp"
TEST_DIR="./final_test"

passed=0
failed=0
total=0

echo "Running tests..."
echo "----------------------------"

while read -r testfile; do
    total=$((total + 1))

    echo ""
    echo "Running: $testfile"

    $EXEC "$testfile"
    exit_code=$?

    filename=$(basename "$testfile")

    # Decide expected exit code from filename
    if [[ "$filename" == *pass* || "$filename" == *valid* ]]; then
        expected=0
    elif [[ "$filename" == *fail* || "$filename" == *invalid* ]]; then
        expected=1
    else
        echo "⚠️  SKIP: Cannot determine expected result"
        continue
    fi

    if [[ $exit_code -eq $expected ]]; then
        echo "✅ PASS (exit=$exit_code)"
        passed=$((passed + 1))
    else
        echo "❌ FAIL (exit=$exit_code, expected=$expected)"
        failed=$((failed + 1))
    fi

done < <(find "$TEST_DIR" -type f -name "*.json" | sort)

echo ""
echo "============================"
echo "Test Summary"
echo "============================"
echo "Passed: $passed"
echo "Failed: $failed"
echo "Total : $total"

# Fail the script if any test failed
if [[ $failed -ne 0 ]]; then
    exit 1
else
    exit 0
fi
