listen, look = map(int, input().split(" "))
listen_name = set()
lilook_name = []
count = 0
for i in range(listen):
    listen_name.add(input().strip())
for i in range(look):
    name = input()
    if name in listen_name:
        lilook_name.append(name)
        count += 1

print(count)
lilook_name.sort()
for name in lilook_name:
    print(name)


#배워간 점. array보다 set이 검색은 훨씬 빠르다. set을 이용해서 푸는 문제였다.