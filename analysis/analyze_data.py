"""
EMS4000 Sensor Data Analysis
Analyzes CSV data from sensor acquisition and generates plots and statistics
"""

import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
from scipy import stats
from pathlib import Path

class SensorDataAnalyzer:
    def __init__(self, csv_file):
        """Initialize analyzer with CSV file path"""
        self.csv_file = csv_file
        self.data = None
        self.stats = {}
        
    def load_data(self):
        """Load CSV data from file"""
        try:
            self.data = pd.read_csv(self.csv_file)
            print(f"Loaded {len(self.data)} samples from {self.csv_file}")
            print(f"Columns: {list(self.data.columns)}")
            return True
        except Exception as e:
            print(f"Error loading data: {e}")
            return False
    
    def calculate_statistics(self):
        """Calculate mean, std, min, max for each sensor channel"""
        if self.data is None:
            print("No data loaded")
            return
        
        # Get all numeric columns (exclude Timestamp)
        numeric_columns = self.data.select_dtypes(include=[np.number]).columns
        numeric_columns = [col for col in numeric_columns if col != 'Timestamp']
        
        print("\n" + "="*60)
        print("STATISTICAL ANALYSIS")
        print("="*60)
        
        for column in numeric_columns:
            values = self.data[column].dropna()
            
            stats = {
                'mean': values.mean(),
                'std': values.std(),
                'min': values.min(),
                'max': values.max(),
                'median': values.median()
            }
            
            self.stats[column] = stats
            
            print(f"\n{column}:")
            print(f"  Mean:   {stats['mean']:.4f}")
            print(f"  Std:    {stats['std']:.4f}")
            print(f"  Min:    {stats['min']:.4f}")
            print(f"  Max:    {stats['max']:.4f}")
            print(f"  Median: {stats['median']:.4f}")
        
        return self.stats
    
    def plot_time_series(self, output_dir='../report/figures'):
        """Plot time series for all sensor channels"""
        if self.data is None:
            print("No data loaded")
            return
        
        Path(output_dir).mkdir(parents=True, exist_ok=True)
        
        # Convert timestamp to seconds
        if 'Timestamp' in self.data.columns:
            time = self.data['Timestamp'] / 1000.0  # ms to seconds
        else:
            time = np.arange(len(self.data))
        
        # Plot acceleration
        if all(col in self.data.columns for col in ['AccelX', 'AccelY', 'AccelZ']):
            fig, ax = plt.subplots(figsize=(12, 6))
            ax.plot(time, self.data['AccelX'], label='X-axis', alpha=0.7)
            ax.plot(time, self.data['AccelY'], label='Y-axis', alpha=0.7)
            ax.plot(time, self.data['AccelZ'], label='Z-axis', alpha=0.7)
            ax.set_xlabel('Time (s)')
            ax.set_ylabel('Acceleration (m/s²)')
            ax.set_title('Accelerometer Data')
            ax.legend()
            ax.grid(True, alpha=0.3)
            plt.tight_layout()
            plt.savefig(f'{output_dir}/acceleration_timeseries.png', dpi=300)
            print(f"Saved: {output_dir}/acceleration_timeseries.png")
            plt.close()
        
        # Plot temperature
        if 'Temperature' in self.data.columns:
            fig, ax = plt.subplots(figsize=(12, 4))
            ax.plot(time, self.data['Temperature'], color='red', alpha=0.7)
            ax.set_xlabel('Time (s)')
            ax.set_ylabel('Temperature (°C)')
            ax.set_title('Temperature Data')
            ax.grid(True, alpha=0.3)
            plt.tight_layout()
            plt.savefig(f'{output_dir}/temperature_timeseries.png', dpi=300)
            print(f"Saved: {output_dir}/temperature_timeseries.png")
            plt.close()
        
        # Plot humidity
        if 'Humidity' in self.data.columns:
            fig, ax = plt.subplots(figsize=(12, 4))
            ax.plot(time, self.data['Humidity'], color='blue', alpha=0.7)
            ax.set_xlabel('Time (s)')
            ax.set_ylabel('Humidity (%)')
            ax.set_title('Humidity Data')
            ax.grid(True, alpha=0.3)
            plt.tight_layout()
            plt.savefig(f'{output_dir}/humidity_timeseries.png', dpi=300)
            print(f"Saved: {output_dir}/humidity_timeseries.png")
            plt.close()
        
        # Plot pressure
        if 'Pressure' in self.data.columns:
            fig, ax = plt.subplots(figsize=(12, 4))
            ax.plot(time, self.data['Pressure'], color='green', alpha=0.7)
            ax.set_xlabel('Time (s)')
            ax.set_ylabel('Pressure (kPa)')
            ax.set_title('Pressure Data')
            ax.grid(True, alpha=0.3)
            plt.tight_layout()
            plt.savefig(f'{output_dir}/pressure_timeseries.png', dpi=300)
            print(f"Saved: {output_dir}/pressure_timeseries.png")
            plt.close()
    
    def plot_histograms(self, output_dir='../report/figures'):
        """Plot histograms/PDFs for all sensor channels"""
        if self.data is None:
            print("No data loaded")
            return
        
        Path(output_dir).mkdir(parents=True, exist_ok=True)
        
        numeric_columns = self.data.select_dtypes(include=[np.number]).columns
        numeric_columns = [col for col in numeric_columns if col != 'Timestamp']
        
        for column in numeric_columns:
            values = self.data[column].dropna()
            
            # Create single plot with histogram + PDF overlay
            fig, ax = plt.subplots(figsize=(8, 6))
            
            # Plot histogram with density normalization
            n, bins, patches = ax.hist(values, bins=30, density=True, alpha=0.6, 
                                       color='skyblue', edgecolor='black', 
                                       label='Histogram (normalized)')
            
            # Plot KDE (Kernel Density Estimation) as PDF
            kde = stats.gaussian_kde(values)
            x_range = np.linspace(values.min(), values.max(), 200)
            ax.plot(x_range, kde(x_range), 'r-', linewidth=2.5, label='PDF (KDE)')
            
            # Add mean line
            mean_val = values.mean()
            ax.axvline(mean_val, color='darkred', linestyle='--', linewidth=2, 
                      label=f'Mean: {mean_val:.4f}')
            
            # Add std dev shading
            std_val = values.std()
            ax.axvspan(mean_val - std_val, mean_val + std_val, 
                      alpha=0.2, color='yellow', label=f'±1σ: {std_val:.4f}')
            
            ax.set_xlabel(column, fontsize=12)
            ax.set_ylabel('Probability Density', fontsize=12)
            ax.set_title(f'{column} Distribution', fontsize=14, fontweight='bold')
            ax.legend(loc='best', fontsize=10)
            ax.grid(True, alpha=0.3)
            
            plt.tight_layout()
            safe_name = column.replace('/', '_').replace(' ', '_')
            plt.savefig(f'{output_dir}/{safe_name}_histogram.png', dpi=300, bbox_inches='tight')
            print(f"Saved: {output_dir}/{safe_name}_histogram.png")
            plt.close()
    
    def generate_report(self, output_file='../report/analysis_results.txt'):
        """Generate text report with statistics"""
        Path(output_file).parent.mkdir(parents=True, exist_ok=True)
        
        with open(output_file, 'w') as f:
            f.write("="*60 + "\n")
            f.write("EMS4000 SENSOR DATA ANALYSIS REPORT\n")
            f.write("="*60 + "\n\n")
            
            f.write(f"Data file: {self.csv_file}\n")
            f.write(f"Number of samples: {len(self.data)}\n")
            f.write(f"Sampling duration: {len(self.data)} seconds (~{len(self.data)/60:.1f} minutes)\n\n")
            
            for column, stats in self.stats.items():
                f.write(f"{column}:\n")
                f.write(f"  Mean:   {stats['mean']:.6f}\n")
                f.write(f"  Std:    {stats['std']:.6f}\n")
                f.write(f"  Min:    {stats['min']:.6f}\n")
                f.write(f"  Max:    {stats['max']:.6f}\n")
                f.write(f"  Median: {stats['median']:.6f}\n\n")
        
        print(f"\nReport saved to: {output_file}")


def main():
    """Main analysis script"""
    # Example usage
    csv_file = '../data/sensor_data.csv'
    
    analyzer = SensorDataAnalyzer(csv_file)
    
    if analyzer.load_data():
        analyzer.calculate_statistics()
        analyzer.plot_time_series()
        analyzer.plot_histograms()
        analyzer.generate_report()
        print("\n✓ Analysis complete!")
    else:
        print("\n✗ Analysis failed - could not load data")
        print(f"  Please ensure {csv_file} exists")


if __name__ == '__main__':
    main()
