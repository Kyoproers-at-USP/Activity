s = input()

x = []
for i in range(len(s)):
    if s[i] not in x:
        x.append(s[i])
print(*x, sep="")