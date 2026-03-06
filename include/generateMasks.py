
# spread masks
for y in range(8):
    for x in range(8):
        pos = 0
        for xoffset in range(-1, 2):
            for yoffset in range(-1, 2):
                if (0 <= x + xoffset <= 7 and 0 <= y + yoffset <= 7):
                    if (xoffset != 0 or yoffset != 0):
                        pos += (1 << (x + xoffset + (y + yoffset) * 8))
        print(hex(pos), ",", sep="")

# jump masks
print("stop here")
for y in range(8):
    for x in range(8):
        pos = 0
        for xoffset in range(-2, 3):
            for yoffset in range(-2, 3):
                if (0 <= x + xoffset <= 7 and 0 <= y + yoffset <= 7):
                    if (not(abs(xoffset) <= 1 and abs(yoffset) <= 1)):
                        pos += (1 << (x + xoffset + (y + yoffset) * 8))
        print(hex(pos), ",", sep="")
