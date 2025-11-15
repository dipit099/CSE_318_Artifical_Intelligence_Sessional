import time
from Heuristic import *
from Board import *




class Game:
# lets write the games rules now along with minimax, alpha beta pruning and file updating
    def __init__(self,file,depth=4,time_limit=3,state=1,row=9,col=6,heuristic=1):
         #print("Lets initialize the game with state + depth + timelimit + board + heuristic")
        self.board=Board(row,col)
        self.depth=depth
        self.heuroScore = 0
        self.state=state  
        self.time_limit=time_limit
        self.moves=0
        self.file=file
        self.isHuman = 1
        self.row=row
        self.col=col 
        self.state_history = {}
        #self.board.display_in_file(state=self.state,moves=0,file=self.file)
        if DEBUG:
            print("Game is read to be played")
        self.display_in_file()

    def read_from_file(self):
        self.file.flush()
        self.file.seek(0)  
        lines = self.file.readlines()

        new_board = Board(self.row, self.col)

        board_lines = []
        line_index = len(lines) - 1
        while line_index >= 0 and len(board_lines) < self.row:
            line = lines[line_index].strip()
            if line and not line.startswith("Human Move") and not line.startswith("Ai Move") and not line.startswith("Ai_1 Move") and not line.startswith("Ai_2 Move"):
                board_lines.insert(0, line)
            line_index -= 1

        # Parse the board state if found
        if len(board_lines) == self.row:
            for i in range(self.row):
                cells = board_lines[i].split()
                if len(cells) != self.col:
                    raise ValueError(f"Expected {self.col} values in row {i}, got {len(cells)}")
                for j in range(self.col):
                    cell_str = cells[j]
                    if cell_str == "0":
                        new_board.grid[i][j].count = 0
                        new_board.grid[i][j].color = None
                    else:
                        
                        try:
                            count = int(cell_str[:-1]) 
                            color = cell_str[-1]       # Extract color (last character)
                            if color not in ['R', 'B']:
                                raise ValueError(f"Invalid color {color} in cell ({i},{j})")
                            new_board.grid[i][j].count = count
                            new_board.grid[i][j].color = color
                        except (ValueError, IndexError):
                            raise ValueError(f"Invalid cell format '{cell_str}' in row {i}, column {j}")

        # Update the game's board
        self.board = new_board
        if DEBUG:
            print("After reading from the file, displaying in console")
            self.display_in_console()

    
    def display_in_file(self):
        self.file.truncate(0)
        self.file.seek(0)
        self.board.display_in_file(self.state,self.moves,self.file) 
        self.file.flush()  

    def display_in_console(self, heruScore = 0):
        self.board.display_in_console(self.state,self.moves,heruScore)

    def start(self):

        if(self.state==1):
            self.human_vs_ai()

        elif(self.state==2):
            self.ai_vs_ai()

        else:
            self.random_vs_ai()


    
    def human_vs_ai(self):
        #print("Starting Human vs AI")
        heuristic = int(input("Set the Heuristic: "))
        if(heuristic==1):
            self.heuristic=heuristic_orb_count_difference
        elif(heuristic==2):
            self.heuristic=heuristic_self_cells_count
        elif(heuristic==3):
            self.heuristic=heuristic_close_to_explosion_cells_count
        elif(heuristic==4):
            self.heuristic=heuristic_edge_corner_power
        elif(heuristic==5):
            self.heuristic=heuristic_center_control
        else:
            print("Wrong Heuristic choice.Switching to default heuristic")
            self.heuristic=self.heuristic_orb_count_difference

        
        while True:
            #reading frome file
            self.read_from_file() 
            #print(f"### Value of isHuman {self.isHuman}")
            if(self.isHuman == 1):
                self.display_in_console()
            else:
                self.display_in_console(self.heuroScore)
            
            #print("Giving moves by AI")
            eval_score,best_move =self.minimax(self.board, self.depth, float('-inf'), float('inf'), True, 'R',self.heuristic,self.time_limit)
            
            
            
            if best_move:
                self.board=self.board.make_move(best_move[0], best_move[1], 'R')
                self.moves += 1
                #overwriting
                #heruScore = eval_score
                self.heuroScore = eval_score
                #print(f"heroscopre {heruScore}")
                self.display_in_file()
                
                if self.board.is_terminal(self.moves):
                    break

            self.read_from_file() 
            self.display_in_console(self.heuroScore)

            humanInput = int(input("Do u want to give input ? Press 1 for YES else Press 2 : "))
            if(humanInput == 1):
                self.isHuman=1
            
                row_index = int(input("Pick up the Row: "))
                col_index = int(input("Pick up the Column: "))
                # check the validity
                if(self.board.grid[row_index][col_index].count == 0 or self.board.grid[row_index][col_index].color == 'B'):
                    #good to go
                    #print("Valid Input from user")?????? done
                    if(row_index<0 or col_index < 0 or row_index >= self.row or col_index >= self.col):
                        print("Invalid input from user. Try again")
                        continue

                    self.board.chain_reaction(row_index, col_index, 'B')
                    self.moves += 1
                    # overwriting
                    self.display_in_file()

                    if self.board.is_terminal(self.moves):
                        break
                    
                    #reading from file
                    # self.read_from_file()
                    # self.display_in_console()
                else:
                    #take the input again
                    print("Invalid move. Try again.")
                    continue
            
            else:
                
                ## choose a random heuristic here
                self.isHuman=2                
                heruFunc = int(random.uniform(1,4))
                #print(f"func {heruFunc}")
                if(heruFunc==1):
                    self.heruFunc=heuristic_orb_count_difference
                elif(heruFunc==2):
                    self.heruFunc=heuristic_self_cells_count
                elif(heruFunc==3):
                    self.heruFunc=heuristic_close_to_explosion_cells_count
                elif(heruFunc==4):
                    self.heruFunc=heuristic_edge_corner_power
                elif(heruFunc==5):
                    self.heruFunc=heuristic_center_control

                eval_score,best_move =self.minimax(self.board, self.depth, float('-inf'), float('inf'), True, 'B',self.heruFunc,self.time_limit)
                if best_move:
                    self.board=self.board.make_move(best_move[0], best_move[1], 'B')
                    self.moves += 1
                    #overwriting
                    self.heuroScore = eval_score
                    #print(f"heroscopre {heruScore}")
                    self.display_in_file()
                    
                    if self.board.is_terminal(self.moves):
                        break
                # self.read_from_file() 
                # self.display_in_console()


        
        winner = 'Human' if any(cell.color == 'R' for row in self.board.grid for cell in row) else 'AI'
        self.display_in_console()
        print(f"Game Over! Winner: {winner} and moves = {self.moves}")



    def random_vs_ai(self):
        #print("Starting Ai vs Ai")

        heuristic_2=int(input("Select the heuristic number : "))

        if(heuristic_2==1):
            self.heuristic_2=heuristic_orb_count_difference
        elif(heuristic_2==2):
            self.heuristic_2=heuristic_self_cells_count
        elif(heuristic_2==3):
            self.heuristic_2=heuristic_close_to_explosion_cells_count
        elif(heuristic_2==4):
            self.heuristic_2=heuristic_edge_corner_power
        elif(heuristic_2==5):
            self.heuristic_2=heuristic_center_control

        while True:

            self.read_from_file() 
            self.display_in_console()
            
            legal_moves = self.board.get_legal_moves('R')
            if legal_moves:
                best_move = random.choice(legal_moves)
                self.board = self.board.make_move(best_move[0], best_move[1], 'R')
                self.moves += 1
                self.display_in_file()

                if self.board.is_terminal(self.moves):
                    break
            else:
                print("Red (Random) has no legal moves!")
                break
            

            self.read_from_file() 
            self.display_in_console()

            _,best_move =self.minimax(self.board, self.depth, float('-inf'), float('inf'), True, 'B',self.heuristic_2,self.time_limit)
            if best_move:
                self.board=self.board.make_move(best_move[0], best_move[1], 'B')
                self.moves += 1
                self.display_in_file()
                if self.board.is_terminal(self.moves):
                    break

        winner = 'Red (Random)' if any(cell.color == 'R' for row in self.board.grid for cell in row) else 'Blue (Ai)'
        self.display_in_console()
        print(f"Game Over! Winner: {winner} and moves = {self.moves}")



            
    def ai_vs_ai(self):
        #print("Starting Ai vs Ai")
        heuristic_1=int(input("Select the heuristic number : "))
        heuristic_2=int(input("Select the heuristic number : "))

        if(heuristic_1==1):
            self.heuristic_1=heuristic_orb_count_difference
        elif(heuristic_1==2):
            self.heuristic_1=heuristic_self_cells_count
        elif(heuristic_1==3):
            self.heuristic_1=heuristic_close_to_explosion_cells_count
        elif(heuristic_1==4):
            self.heuristic_1=heuristic_edge_corner_power
        elif(heuristic_1==5):
            self.heuristic_1=heuristic_center_control

        if(heuristic_2==1):
            self.heuristic_2=heuristic_orb_count_difference
        elif(heuristic_2==2):
            self.heuristic_2=heuristic_self_cells_count
        elif(heuristic_2==3):
            self.heuristic_2=heuristic_close_to_explosion_cells_count
        elif(heuristic_2==4):
            self.heuristic_2=heuristic_edge_corner_power
        elif(heuristic_2==5):
            self.heuristic_2=heuristic_center_control

        while True:

            self.read_from_file() 
            self.display_in_console()
            
            if self.moves==0:
                random_row = random.randint(0, self.row - 1)
                random_col = random.randint(0, self.col - 1)
                best_move=[random_row,random_col]
            else:
                eval_score,best_move =self.minimax(self.board, self.depth, float('-inf'), float('inf'), True, 'R',self.heuristic_1,self.time_limit)
            
            if best_move:
                self.board=self.board.make_move(best_move[0], best_move[1], 'R')
                self.moves += 1
               
                self.display_in_file()

                if self.board.is_terminal(self.moves):
                    break
            

            self.read_from_file() 
            self.display_in_console()

            eval_score,best_move =self.minimax(self.board, self.depth, float('-inf'), float('inf'), True, 'B',self.heuristic_2,self.time_limit)
            if best_move:
                self.board=self.board.make_move(best_move[0], best_move[1], 'B')
                self.moves += 1
                heruScore = eval_score

                self.display_in_file()
                
                if self.board.is_terminal(self.moves):
                    break

        winner = 'Red (AI_1)' if any(cell.color == 'R' for row in self.board.grid for cell in row) else 'Blue (AI_2)'
        self.display_in_console()
        print(f"Game Over! Winner: {winner} and moves = {self.moves}")



    def minimax(self, board, depth, alpha, beta, maximizing_player, player_color, heuristic, time_limit, start_time=None):
        if start_time is None:
            start_time = time.time()  

      
        elapsed = time.time() - start_time
        
        if elapsed > time_limit:
            if DEBUG:
                print("Time limit exceeded, returning heuristic evaluation")
            return heuristic(board, player_color), None

        opponent_color = 'R' if player_color == 'B' else 'B'

        if depth == 0 or board.is_terminal(self.moves):
            return heuristic(board, player_color), None

        legal_moves = board.get_legal_moves(player_color if maximizing_player else opponent_color)
        # if DEBUG:
        #     print(f"Legal moves count: {len(legal_moves)}")

        if maximizing_player:
            max_eval = float('-inf')
            best_move = None
            for idx, move in enumerate(legal_moves):
                #if DEBUG:
                    #print(f"Max node exploring move {idx+1}/{len(legal_moves)}: {move}")
                new_board = board.make_move(move[0], move[1], player_color)
                eval, _ = self.minimax(new_board, depth - 1, alpha, beta, False, player_color, heuristic, time_limit, start_time)
                if eval > max_eval:
                    max_eval = eval
                    best_move = move
                    
                alpha = max(alpha, eval)
                if beta <= alpha:
                    break
            return max_eval, best_move
        else:
            min_eval = float('inf')
            best_move = None
            for idx, move in enumerate(legal_moves):
                #if DEBUG:
                    #print(f"Min node exploring move {idx+1}/{len(legal_moves)}: {move}")
                new_board = board.make_move(move[0], move[1], opponent_color)
                eval, _ = self.minimax(new_board, depth - 1, alpha, beta, True, player_color, heuristic, time_limit, start_time)
                if eval < min_eval:
                    min_eval = eval
                    best_move = move

                beta = min(beta, eval)
                if beta <= alpha:
                    break
            return min_eval, best_move