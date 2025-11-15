from Game import *
import random

def main():

    file = open("gamestate.txt", "w+")
    #file.write("This will overwrite the file every time.\n")

    state = int(input("1. Human vs AI\n2. AI vs AI\n3. Random vs Ai\nSet the State:"))
    # row = int(input("Set the Row: "))
    # col = int(input("Set the Column: "))
        
    # depth = int(input("Set the depth: "))
    # time_limit = int(input("Set the time_limit: "))

    #mygame= Game(file=file,depth=depth,time_limit=time_limit,state=state,row=row,col=col)

    # choosing a random num from 1 to 5 as integer only
    
     

    mygame= Game(file=file,depth=1,time_limit=3,state=state,row=9,col=6)
    mygame.display_in_file()
    start_time = time.time()
    mygame.start()
    end_time = time.time()  
    
    elapsed_time = end_time - start_time
    print(f"\nTotal time taken: {elapsed_time:.2f} seconds")



    file.close()

if __name__ == "__main__":
    main()

