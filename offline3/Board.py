from Cell import Cell
from collections import deque
import copy
DEBUG = 0

class Board:
    def __init__(self, row=9, col=6):
        self.row=row
        self.col=col 
        self.grid = []
        for i in range(row):
            current_row  = []
            for j in range(col):
                current_row.append(Cell(i,j,row,col))
            self.grid.append(current_row)

    def is_terminal(self,moves):
        if(moves<=1):
            return False
        colors = set()
        for row in self.grid:
            for cell in row:
                if cell.color:
                    colors.add(cell.color)
        return len(colors) <= 1


    def get_legal_moves(self, color):
        legal = []
        for r in range(self.row):
            for c in range(self.col):
                cell = self.grid[r][c]
                if cell.color is None or cell.color == color:
                    legal.append((r, c))
                    
        # if DEBUG:
        #     print(f"Total legal moves found: {len(legal)}")
        return legal


    def make_move(self, r, c, color):
        new_board =copy.deepcopy(self)
        new_board.chain_reaction(r, c, color)
        return new_board
    
  
    def chain_reaction(self, r, c, color):
        # Add the orb to the initial cell
        self.grid[r][c].count += 1
        self.grid[r][c].color = color

        queue = deque()

        # Use a 2D visited flag to prevent multiple enqueues at the same time
        visited = [[False for _ in range(self.col)] for _ in range(self.row)]

        # Check all cells for potential explosions initially
        for i in range(self.row):
            for j in range(self.col):
                if self.grid[i][j].count >= self.grid[i][j].critical_mass:
                    queue.append((i, j))
                    visited[i][j] = True  # Mark as queued

        while queue:
            if DEBUG:
                print(f"Queue size: {len(queue)}")

            curr_row_index, curr_coln_index = queue.popleft()
            visited[curr_row_index][curr_coln_index] = False  # Allow requeueing later if needed

            current_cell = self.grid[curr_row_index][curr_coln_index]

            # Explode the current cell
            current_cell.count -= current_cell.critical_mass
            if current_cell.count == 0:
                current_cell.color = None

            # Distribute orbs to neighbors
            for dr, dc in [(-1, 0), (1, 0), (0, -1), (0, 1)]:
                nr, nc = curr_row_index + dr, curr_coln_index + dc
                if 0 <= nr < self.row and 0 <= nc < self.col:
                    updated_cell = self.grid[nr][nc]
                    updated_cell.count += 1
                    updated_cell.color = color

                    # Enqueue if it now qualifies to explode and isn't already in the queue
                    if updated_cell.count >= updated_cell.critical_mass and not visited[nr][nc]:
                        queue.append((nr, nc))
                        visited[nr][nc] = True  # Mark as queued

            if self.is_terminal(moves=2):
                return
        
    def display_in_console(self, state, moves, aiscore= -1):
        RED = '\033[91m'
        BLUE = '\033[94m'
        WHITE = '\033[97m'
        RESET = '\033[0m'

        # Header
        print("=================================")
        if state == 1 and moves != 0:
            # jodi ai dey tahole heruo score dekhabo for ai too
            if(aiscore == -1):
                print(f"Human Move:  {moves} " if moves % 2 == 0 else f"Ai Move:  {moves} | Heuristic Score:  {aiscore} |")
            else:
                print(f"Human Move:  {moves} | Heuristic Score:  {aiscore} | " if moves % 2 == 0 else f"Ai Move:  {moves} | Heuristic Score:  {aiscore} |")

        elif state == 2 and moves != 0:
            print(f"Ai_1 Move:  {moves}" if moves % 2 == 1 else f"Ai_2 Move:  {moves}")

        elif state == 3 and moves != 0:
            print(f"Random Move:  {moves}" if moves % 2 == 1 else f"Ai Move:  {moves}")

        # Top border
        horizontal_line = "┌" + "───┬" * (self.col - 1) + "───┐"
        print(horizontal_line)

        # Rows
        for i in range(self.row):
            row_line = "│"
            for j in range(self.col):
                cell = self.grid[i][j]
                if cell.count != 0:
                    if cell.color == 'R':
                        color_code = RED
                    elif cell.color == 'B':
                        color_code = BLUE
                    else:
                        color_code = WHITE

                    content = f"{cell.count}{cell.color}"
                    row_line += f"{color_code}{content:>3}{RESET}│"
                else:
                    row_line += "  0│"

            print(row_line)

            # Middle or bottom border
            if i != self.row - 1:
                middle_line = "├" + "───┼" * (self.col - 1) + "───┤"
                print(middle_line)
            else:
                bottom_line = "└" + "───┴" * (self.col - 1) + "───┘"
                print(bottom_line)

        print("=================================")

    def display_in_file(self,state,moves,file):
     
        if(state==1):
            #human vs ai
            if(moves%2==1):
                #human
                file.write(f"Human Move: {moves}\n")
            
            else:
                # ai 
                file.write(f"Ai Move: {moves}\n")
                

        elif(state==2):
            if(moves%2==1):
                #ai 1
                file.write(f"Ai_1 Move: {moves}\n")
            else:
                # ai 2
                file.write(f"Ai_2 Move: {moves}\n")

        elif(state==3):
            if(moves%2==1):
                #ai 1
                file.write(f"Random Move: {moves}\n")
            else:
                # ai 2
                file.write(f"Ai Move: {moves}\n")

            # ai vs ai
        for i in range(self.row):
            for j in range(self.col):
                if(self.grid[i][j].count != 0):
                    file.write(f"{self.grid[i][j].count}{self.grid[i][j].color} ")
                else:
                     file.write("0 ")  # not file.write("0", end=' ')
            file.write("\n") 


