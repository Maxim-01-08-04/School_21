
if [ ! -f "test1.txt" ] || [ ! -f "test2.txt" ] || [ ! -f "patterns.txt" ]; then
    echo "Ошибка: тестовые файлы не найдены в директории проекта"
    echo "Создайте следующие файлы вручную:"
    echo "1. test1.txt"
    echo "2. test2.txt"
    echo "3. patterns.txt"
    exit 1
fi

compare_output() {
    local command1=$1
    local command2=$2
    local description=$3
    
    echo "TESTING: $description"
    
    eval "$command1" > s21_output.txt
    eval "$command2" > grep_output.txt
    
    if diff -q s21_output.txt grep_output.txt > /dev/null; then
        echo "SUCCESS: $description"
    else
        echo "FAIL: $description"
        echo "s21_grep output:"
        cat s21_output.txt
        echo "grep output:"
        cat grep_output.txt
    fi
    
    echo "----------------------------------------"
}

compare_output "./s21_grep pattern test1.txt" "grep pattern test1.txt" "Basic search"
compare_output "./s21_grep -i PATTERN test1.txt" "grep -i PATTERN test1.txt" "Case insensitive search"
compare_output "./s21_grep -v pattern test1.txt" "grep -v pattern test1.txt" "Inverted search"
compare_output "./s21_grep -c pattern test1.txt test2.txt" "grep -c pattern test1.txt test2.txt" "Count matches"
compare_output "./s21_grep -l pattern test1.txt test2.txt" "grep -l pattern test1.txt test2.txt" "Files with matches"
compare_output "./s21_grep -n pattern test1.txt" "grep -n pattern test1.txt" "Line numbers"
compare_output "./s21_grep -h pattern test1.txt test2.txt" "grep -h pattern test1.txt test2.txt" "No filename prefix"
compare_output "./s21_grep -s pattern nofile.txt" "grep -s pattern nofile.txt" "Suppress error messages"
compare_output "./s21_grep -f patterns.txt test1.txt" "grep -f patterns.txt test1.txt" "Pattern from file"
compare_output "./s21_grep -o pattern test1.txt" "grep -o pattern test1.txt" "Only matching parts"
compare_output "./s21_grep -e pattern -e line test1.txt" "grep -e pattern -e line test1.txt" "Multiple patterns"

rm -f s21_output.txt grep_output.txt

echo "Testing complete"