
while True:
    string = input()
    if string == "end":
        break
    istrue = ""
    isinaeiou = False
    lastchar = ""
    moumcount = 0
    jaumcount = 0
    for char in string:
        if lastchar == char:
                istrue = "not "
                break
        if char in "aeiouAEIOU":
            isinaeiou = True
            if char in "eoEO":
                lastchar = ""
            else:
                lastchar = char
            jaumcount = 0
            moumcount += 1
            if moumcount == 3:
                istrue = "not "
                break
        else:
            lastchar = char
            moumcount = 0
            jaumcount += 1
            if jaumcount == 3:
                istrue = "not "
                break
    if not isinaeiou:
        istrue = "not "
    print("<" + string + "> is " + istrue + "acceptable.")