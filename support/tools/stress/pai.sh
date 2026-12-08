# 先编译：g++ -std=c++17 -O2 gen.cpp -o gen（sol、bf 同理），再执行 bash pai.sh。
(
    set -e
    for ((i=1; ; i++)); do
        echo $i
        ./gen > in
        ./sol < in > out
        ./bf < in > ans
        diff -Z ans out
    done
)
