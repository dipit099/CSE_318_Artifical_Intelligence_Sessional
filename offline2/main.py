import matplotlib.pyplot as plt
import pandas as pd
import numpy as np

# Load your data
data = pd.read_csv('results.csv')

# Filter only the graphs you want to display (G1-G10)
graph_names = [f'G{i}' for i in range(1, 4)]
data = data[data['Name'].isin(graph_names)]  # Changed 'Problem' to 'Name'

# Prepare algorithm names and their corresponding columns
algorithms = {
    'Randomized': 'Simple Randomized',        # Updated column names
    'Greedy': 'Simple greedy',                # Updated column names
    'Semi-Greedy': 'Semi Greedy',             # Updated column names
    'Local Search': 'Local_Search_Avg',       # Updated column names
    'GRASP': 'Grasp_Best_Value'               # Updated column names
}

# Set up the plot
plt.figure(figsize=(14, 8))
bar_width = 0.15
index = np.arange(len(data))

# Create bars for each algorithm
for i, (algo_name, col_name) in enumerate(algorithms.items()):
    plt.bar(index + i*bar_width, data[col_name], bar_width, label=algo_name)

# Add known best values (column name remains the same)
plt.bar(index + len(algorithms)*bar_width, data['KnownBest'], bar_width, 
        label='Known Best', color='black', alpha=0.6)

# Customize the plot
plt.xlabel('Graph Instances', fontsize=12)
plt.ylabel('Cut Weight', fontsize=12)
plt.title('MAX-CUT Algorithm Performance Comparison (G1-G10)', fontsize=14, pad=20)
plt.xticks(index + bar_width*2, data['Name'])  # Changed 'Problem' to 'Name'
plt.legend(bbox_to_anchor=(1.05, 1), loc='upper left')
plt.grid(axis='y', linestyle='--', alpha=0.7)

# Add value labels on top of bars
for i, graph in enumerate(data['Name']):      # Changed 'Problem' to 'Name'
    for j, (algo_name, col_name) in enumerate(algorithms.items()):
        value = data.loc[data['Name'] == graph, col_name].values[0]  # Changed 'Problem' to 'Name'
        plt.text(index[i] + j*bar_width, value + 50, f'{int(value)}', 
                ha='center', va='bottom', fontsize=8, rotation=90)

# Adjust layout and save
plt.tight_layout()
plt.savefig('algorithm_comparison.png', dpi=300, bbox_inches='tight')
plt.show()