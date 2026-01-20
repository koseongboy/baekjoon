num = int(input())
mystring = []

for i in range(num):
    mystring.append(input())

for string in mystring:
    countstring = {}
    string = string.replace(" ", "")
    for char in string:
        if char in countstring:
            countstring[char] += 1
        else:
            countstring[char] = 1
    max = 0
    for a in countstring:
        if countstring[a] > max:
            max = countstring[a]
            maxchar = a
        elif countstring[a] == max:
            maxchar = "?"
    print(maxchar)