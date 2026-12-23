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

def render(arr,dim):
    for r in range(dim[0]):
        for c in range(dim[1]):
            print(arr[r][c], end=" ")
        print()

def get_pos(val,arr,dim):
    for r in range(dim[0]):
            for c in range(dim[1]):
                if arr[r][c] == val:
                    return (r,c)

def move(val,arr,dim,stored = (-1,-1)):
    if stored[0] == -1:
        pos = get_pos('@',arr,dim)
    else:
        pos = stored
    for p in [(-1,0),(0,1),(1,0),(0,-1)]: #clockwise; so up, right, down, left
        sel_r = pos[0]+p[0]
        sel_c = pos[1]+p[1]
        if (0 <= sel_r < d[0]) and (0 <= sel_c < d[1]): #selected position is not off-board
            if val == arr[sel_r][sel_c]: #selected position is the user requested block to move
                #print(pos[0],pos[1])
                arr[pos[0]][pos[1]] = val
                arr[sel_r][sel_c] = '@'
                return (sel_r,sel_c) #get new @ position
    return pos #block was not in movable range, @ position not changed
fits = False
while not fits:
    rows = int(input("Puzzle Rows?\n"))
    cols = int(input("Puzzle Cols?\n"))
    if rows*cols <=63:
        fits = True
    else:
        print("Puzzle size must not be greater than 63")
d = [rows,cols]
size = rows*cols
charset = [chr(n) for n in range(64,64+(size))]
cur_set = random.sample(charset,size)
cur_board = populate(d,cur_set)
goal_board = populate(d,charset)

#gameloop start
print("Your goal:")
render(goal_board,d)
print("--------------------")
cur_pos = get_pos('@',cur_board,d)
while(cur_board != goal_board):
    while True:
        render(cur_board,d)
        print("Move? (or type goal to view your goal again)")
        sel = input()
        if sel == 'goal':
            print("Your goal:")
            render(goal_board,d)
            print("--------------------")
        elif sel not in charset:
            print("Block Doesn't Exist")
        else:
            new_pos = move(sel,cur_board,d,cur_pos)
            if new_pos == cur_pos:
                print("Invalid Move")
            else:
                cur_pos = new_pos
                break
render(cur_board,d)
print("Solved!")
