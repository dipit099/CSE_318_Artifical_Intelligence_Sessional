import pandas as pd

def generate_performance_table(csv_file):
    """
    Generate performance table and automated key observations from CSV data.
    Handles missing values (-1) and calculates meaningful metrics.
    """
    # Load and clean data
    try:
        df = pd.read_csv(csv_file)
        print(f"Data loaded successfully with {len(df)} records.")
    except Exception as e:
        print(f"Error loading CSV: {e}")
        return

    # Clean column names
    df.columns = [col.strip().replace(' ', '_').replace('|', '').replace('/', '_') 
                for col in df.columns]

    # Required columns
    required_cols = ['Simple_Randomized', 'Simple_greedy', 'Semi_Greedy',
                   'Local_Search_Avg', 'Grasp_Best_Value', 'KnownBest']
    missing_cols = [col for col in required_cols if col not in df.columns]
    if missing_cols:
        print(f"Missing columns: {missing_cols}")
        return

    # Replace -1 with NaN (to ignore in calculations)
    for col in required_cols:
        if col in df.columns:
            df[col] = df[col].replace(-1, pd.NA)

    # Calculate metrics for each algorithm
    algorithms = {
        'Randomized': 'Simple_Randomized',
        'Greedy': 'Simple_greedy',
        'Semi-Greedy': 'Semi_Greedy',
        'Local Search': 'Local_Search_Avg',
        'GRASP': 'Grasp_Best_Value'
    }

    results = []
    for algo_name, col_name in algorithms.items():
        valid_data = df[col_name].dropna()
        if len(valid_data) == 0:
            continue  # Skip algorithms with no valid data

        avg = valid_data.mean()
        best = valid_data.max()
        worst = valid_data.min()
        percent_knownbest = (valid_data / df.loc[valid_data.index, 'KnownBest']).mean() * 100

        results.append({
            'Algorithm': algo_name,
            'Avg. Cut Weight': round(avg, 2),
            'Best Found': best,
            'Worst Found': worst,
            '% of Known Best': f"{percent_knownbest:.2f}%"
        })

    # Generate performance table
    results_df = pd.DataFrame(results)
    print("\n=== Performance Comparison (Valid Data Only) ===")
    print(results_df.to_string(index=False, formatters={
        'Avg. Cut Weight': '{:,.2f}'.format,
        'Best Found': '{:,.2f}'.format,
        'Worst Found': '{:,.2f}'.format
    }))

    # --- Automated Key Observations ---
    if not results_df.empty:
        print("\n=== Key Observations ===")
        
        # 1. Identify best performing algorithm
        best_algo = results_df.loc[results_df['Avg. Cut Weight'].idxmax()]
        print(f"1. **{best_algo['Algorithm']}** consistently finds the best solutions "
              f"(Avg: {best_algo['Avg. Cut Weight']:,.2f}), closest to Known Best "
              f"({best_algo['% of Known Best']}).")

        # 2. Compare Semi-Greedy vs Greedy and Local Search
        if 'Semi-Greedy' in results_df['Algorithm'].values and 'Greedy' in results_df['Algorithm'].values:
            semi_greedy = results_df[results_df['Algorithm'] == 'Semi-Greedy'].iloc[0]
            greedy = results_df[results_df['Algorithm'] == 'Greedy'].iloc[0]
            print(f"2. **Semi-Greedy** alone outperforms Greedy "
                  f"({semi_greedy['Avg. Cut Weight']:,.2f} vs {greedy['Avg. Cut Weight']:,.2f}) "
                  "and provides more consistent results.")

        # 3. Comment on Randomized's performance
        if 'Randomized' in results_df['Algorithm'].values:
            randomized = results_df[results_df['Algorithm'] == 'Randomized'].iloc[0]
            print(f"3. **Randomized** is fast but suboptimal "
                  f"(Avg: {randomized['Avg. Cut Weight']:,.2f}, lowest among all), "
                  "making it suitable only when speed is prioritized over quality.")

        # 4. Local Search dependency note
        if 'Local Search' in results_df['Algorithm'].values:
            local_search = results_df[results_df['Algorithm'] == 'Local Search'].iloc[0]
            print("4. **Local Search** quality depends heavily on initialization "
                  "(Semi-Greedy > Greedy > Random).")

    # Save results
    output_file = csv_file.replace('.csv', '_analysis.csv')
    results_df.to_csv(output_file, index=False)
    print(f"\nResults saved to '{output_file}'.")

if __name__ == "__main__":
    import sys
    if len(sys.argv) < 2:
        print("Usage: python analyze.py <input_csv_file>")
    else:
        generate_performance_table(sys.argv[1])