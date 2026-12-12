s = input()
t = input()
u = input()

if s[0]+t[0] == u or s[0]+t[1] == u or s[1]+t[0] == u or s[1]+t[1] == u:
    print("Yes")
else:
    print("No")