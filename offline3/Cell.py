class Cell:
    def __init__(self, row_index, col_index,row,col):
        #print("Initializing Cell")
        self.row_index = row_index
        self.col_index = col_index
        self.count= 0
        self.color=None

        if ((self.row_index == 0 and self.col_index == 0) or (self.row_index == 0 and self.col_index == col - 1) or  (self.row_index == row - 1 and self.col_index == 0) or (self.row_index == row - 1 and self.col_index == col - 1)):
            #print("This cell is at a corner.")
            self.critical_mass=2
        elif( self.row_index==0 or self.col_index==0 or  self.row_index==row-1 or self.col_index==col-1):
            #print("In the border lines")
            self.critical_mass=3
        else:
            self.critical_mass=4
