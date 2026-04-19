import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns
import numpy as np

class SmartCityAnalyzer:
    """
    Class to analyze data from PIR and Ultrasonic sensors to optimize
    street lighting intensity based on human and vehicle presence.
    """
    def __init__(self, pir_file, ultra_file):
        self.pir_file = pir_file
        self.ultra_file = ultra_file
        self.df = None
        self.baseline_dist = 80 # Baseline distance when no vehicles are detected

    def load_and_merge_data(self):
        """
        Loads CSV files and merges them based on Date and Time timestamps.
        """
        try:
            # Load individual sensor data
            df_pir = pd.read_csv(self.pir_file)
            df_ultra = pd.read_csv(self.ultra_file)

            # Merge dataframes on 'Date' and 'Time' to align sensor readings
            self.df = pd.merge(df_ultra, df_pir, on=['Date', 'Time'])
            
            # Vehicle detection logic based on ultrasonic distance threshold
            self.df['Is_Vehicle'] = self.df['Distance_cm'].apply(
                lambda x: 1 if x < (self.baseline_dist - 15) else 0
            )
            
            # Human detection logic based on PIR motion status
            self.df['Is_Human'] = self.df['Motion_Status'].apply(
                lambda x: 1 if x == "MOTION" else 0
            )
            
            # Adaptive lighting logic: High intensity if presence is detected
            self.df['Required_Intensity'] = self.df.apply(
                lambda r: 300 if (r['Is_Vehicle'] == 1 or r['Is_Human'] == 1) else 50, axis=1
            )
            
            print("Data merged and processed successfully!")
            return True
        except Exception as e:
            print(f"Error during data processing: {e}")
            return False

    def plot_results(self):
        """
        Generates visualizations for sensor data and final lighting output.
        """
        fig, axes = plt.subplots(4, 1, figsize=(12, 16), sharex=True)
        time_labels = self.df['Time']

        # Plot 1: Vehicle presence (Step chart)
        axes[0].step(time_labels, self.df['Is_Vehicle'], color='blue', label='Vehicles')
        axes[0].set_title("Vehicle Tracking (Ultrasonic Data Analysis)")
        axes[0].grid(True, linestyle='--', alpha=0.7)

        # Plot 2: Human presence (Step chart)
        axes[1].step(time_labels, self.df['Is_Human'], color='orange', label='Humans')
        axes[1].set_title("Human Tracking (PIR Data Analysis)")
        axes[1].grid(True, linestyle='--', alpha=0.7)

        # Plot 3: Ambient Light Intensity
        axes[2].plot(time_labels, self.df['Intensity'], color='gold', label='LDR')
        axes[2].set_title("Ambient Light Intensity (LDR Data)")
        axes[2].fill_between(time_labels, self.df['Intensity'], color='gold', alpha=0.2)

        # Plot 4: Smart Lighting PWM Output
        axes[3].plot(time_labels, self.df['Required_Intensity'], color='green', marker='o', linestyle='--')
        axes[3].set_title("Final Adaptive Lighting Output (Target Intensity)")
        axes[3].set_xlabel("Time (HH:MM:SS)")

        plt.xticks(rotation=45)
        plt.tight_layout()
        plt.show()

# Execution block
if __name__ == "__main__":
    # Ensure pir_data.csv and ultra.csv exist in the same directory
    analyzer = SmartCityAnalyzer('pir_data.csv', 'ultra.csv')
    if analyzer.load_and_merge_data():
        analyzer.plot_results()