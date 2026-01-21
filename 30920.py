import sys
input = sys.stdin.readline

num, length = map(int, input().split(" "))
words = dict()
for _ in range(num):
    word = input().strip()
    if length <= len(word):
        if word in words:
            words[word] += 1
        else:
            words[word] = 1
result = sorted(words.items(), key=lambda x: (-x[1], -len(x[0]), x[0]))
for word, count in result:
    print(word)
