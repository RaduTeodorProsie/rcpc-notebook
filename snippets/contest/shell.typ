// Name: Shell
#import "/snippets/sheet.typ": lib
#lib(
  [Time, memory], [`/usr/bin/time -v ./sol < big`: "Maximum resident" in kB. \ Crash above 256 MB: `(ulimit -v 262144; ./sol < big)`. \ Both without sanitizers],
  [Time limit], [`timeout 2 ./sol < in; echo $?` (124: too slow)],
  [All samples], [`for i in *.in; do echo $i; ./sol < $i |` \ `diff -Z - ${i%.in}.ans; done` (`-Z`: trailing spaces are fine)],
  [Interactive], [`mkfifo p; ./sol < p | tee /dev/stderr | ./judge > p` \ (`tee` shows what `sol` says; `judge.cpp` is yours)],
  [Crash, loop], [build with `g++ -g`, then `gdb ./sol`: `run < in` (a loop: Ctrl-C), `bt` (where), `f 2` (go to frame 2), `p x` (print), `q`],
  [Compare], [`diff -y --suppress-common-lines o1 o2`; `cat -A o1` shows spaces before `$` (line end) and `\r` as `^M`],
  [Stuck], [screen frozen: Ctrl-Q. Vim gone (Ctrl-Z): `fg`. Ctrl-C ignored: #box[Ctrl-Z], `kill -9 %%`. Garbled terminal: `reset`],
  [Search], [Ctrl-R: earlier commands. `grep -rn text .`: in all files],
)
