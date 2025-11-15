
import random

from Board import *

def heuristic_orb_count_difference(board, ai_color):  ## cell r modhokar count soho gunbo  !
    opponent_color = 'R' if ai_color == 'B' else 'B'
    ai_orbs = 0
    opp_orbs = 0
    for row in board.grid:
        for cell in row:
            if cell.color == ai_color:
                ai_orbs += cell.count
            elif cell.color == opponent_color:
                opp_orbs += cell.count
    
    
    return ai_orbs - opp_orbs


    


def heuristic_self_cells_count(board,ai_color):   ## just koeta cell kar koeta
    opponent_color = 'R' if ai_color == 'B' else 'B'
    ai_cells = 0
    opp_cells = 0
    for row in board.grid:
        for cell in row:
            if cell.color == ai_color:
                ai_cells += 1
            elif cell.color == opponent_color:
                opp_cells += 1
    return ai_cells - opp_cells


def heuristic_close_to_explosion_cells_count(board, ai_color):   # close to exploding 
    score = 0
    for r in range(board.row):
        for c in range(board.col):
            cell = board.grid[r][c]
            if cell.color == ai_color:
                critical = cell.critical_mass
                if cell.count == critical - 1:
                    score += 3
                elif cell.count == critical - 2:
                    score += 1
    return score

def heuristic_edge_corner_power( board, ai_color):   # corner -> more power ;
    score = 0
    corners = [(0, 0), (0, board.col-1), (board.row-1, 0), (board.row-1, board.col-1)]
    edges = [(r, c) for r in range(board.row) for c in range(board.col)
            if r in (0, board.row-1) or c in (0, board.col-1)]

    for r, c in corners:
        if board.grid[r][c].color == ai_color:
            score += 6
    for r, c in edges:
        if board.grid[r][c].color == ai_color:
            score += 5


    return score


def heuristic_center_control(board, ai_color):
    score = 0
    center_rows = range(board.row // 3, 2 * board.row // 3)
    center_cols = range(board.col // 3, 2 * board.col // 3)

    for r in center_rows:
        for c in center_cols:
            cell = board.grid[r][c]
            if cell.color == ai_color:
                score += 2  
    return score


# write code for a heuristic to priorritize the mirror cell of last move
def heuristic_mirror_cell(board, last_move, ai_color):
    if last_move is None:
        return 0

    opponent_color = 'R' if ai_color == 'B' else 'B'
    mirror_row = board.row - 1 - last_move[0]
    mirror_col = board.col - 1 - last_move[1]
    mirror_cell = board.grid[mirror_row][mirror_col]

    if mirror_cell.color == ai_color:
        return 5
    elif mirror_cell.color == opponent_color:
        return -5
    else:
        return 0

    
