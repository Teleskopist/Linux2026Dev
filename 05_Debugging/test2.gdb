set pagination off
set confirm off

set $iteration = 0
break range.c:23

commands
    silent
    
    set $iteration = $iteration + 1

    if $iteration >= 28 && $iteration <= 35
        printf "@@@ start=%ld stop=%ld step=%ld i=%ld\n", start, stop, step, i
    end    
    
    c
end

run -100 100 3 > /dev/null
quit
