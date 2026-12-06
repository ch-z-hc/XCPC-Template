# 在 Bash 整段粘贴，或保存为 pai.sh 后执行 bash pai.sh。逐行输入时，最后的 ) 开始执行。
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
