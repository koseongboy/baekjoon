strings = []
line = []
count = 0

for _ in range(5):
    line = list(input())
    strings.append(line)
    count = max(count, len(line))

for i in range(count):
    for j in range(5):
        if i < len(strings[j]):
            print(strings[j][i], end='')
