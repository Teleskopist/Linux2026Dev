set pagination off
set confirm off

break range.c:23 if i % 5 == 0

commands
    silent
    printf "@@@ start=%ld stop=%ld step=%ld i=%ld\n", start, stop, step, i
    c
end

run 1 12 > /dev/null
quit
