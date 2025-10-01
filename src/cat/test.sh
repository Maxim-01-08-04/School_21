CAT=./s21_cat
TEST_FILE=test_file.txt
RESULT=test_result.txt
EXPECTED=expected_result.txt

echo -e "Line 1\n\nLine 3\n\tTabbed line\nLine with\vcontrol\fchars" > "$TEST_FILE"

FLAGS=("-b" "-e" "-n" "-s" "-t" "-v" "--number" "--number-nonblank" "--squeeze-blank")
for flag in "${FLAGS[@]}"; do
    echo "Testing $flag..."
    cat $flag "$TEST_FILE" > "$EXPECTED"
    "$CAT" $flag "$TEST_FILE" > "$RESULT"
    if diff -q "$RESULT" "$EXPECTED" >/dev/null; then
        echo "  PASS: $flag"
    else
        echo "  FAIL: $flag"
        exit 1
    fi
done

echo "Testing flag combinations..."
cat -b -e "$TEST_FILE" > "$EXPECTED"
"$CAT" -b -e "$TEST_FILE" > "$RESULT"
diff -q "$RESULT" "$EXPECTED" || { echo "  FAIL: -b -e"; exit 1; }
echo "  PASS: -b -e"

rm -f "$TEST_FILE" "$RESULT" "$EXPECTED"
echo "All tests passed!"