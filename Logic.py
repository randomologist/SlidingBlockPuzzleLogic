import random
def populate(dim,chars):
    pos = 0
    board = []
    for _ in range(dim[0]):
        row = []
        for _ in range(dim[1]):
           row.append(chars[pos])
           pos=pos+1
        board.append(row)
    return board

def render(arr,d):
    for r in range(d[0]):
        for c in range(d[1]):
            print(arr[r][c], end=" ")
        print()
rows = int(input("Puzzle Rows?\n"))
cols = int(input("Puzzle Cols?\n"))
d = [rows,cols]
size = rows*cols
charset = [chr(n) for n in range(64,64+(size))]
goal_set = random.sample(charset,size)
init_board = populate(d,charset)
render(init_board,d)