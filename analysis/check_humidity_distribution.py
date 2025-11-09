"""
Humidity time series analysis to check for drift
"""

import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
from scipy import stats

# Load data
df = pd.read_csv('../data/sensor_data.csv')

# Convert timestamp to seconds
time = df['Timestamp'] / 1000.0

# Create plot with humidity over time
fig, ax = plt.subplots(figsize=(10, 5))

ax.plot(time, df['Humidity'], 'purple', alpha=0.7, linewidth=1.0, label='AHT20 Humidity')
z = np.polyfit(time, df['Humidity'], 1)
p = np.poly1d(z)
ax.plot(time, p(time), "r--", alpha=0.8, linewidth=2,
        label=f'Linear trend: {z[0]*60:.4f}% RH/min')
ax.set_xlabel('Time (s)', fontsize=11)
ax.set_ylabel('Relative Humidity (% RH)', fontsize=11)
ax.set_title('AHT20 Humidity over Time', fontsize=12, fontweight='bold')
ax.grid(True, alpha=0.3)
ax.legend(fontsize=10)

plt.tight_layout()
plt.savefig('../report/figures/humidity_timeseries.png', dpi=300)
print("Saved: ../report/figures/humidity_timeseries.png")

# Print statistics
print("\n" + "="*60)
print("HUMIDITY TREND ANALYSIS")
print("="*60)
print(f"\nAHT20 Humidity:")
print(f"  Mean: {df['Humidity'].mean():.4f}% RH")
print(f"  Std:  {df['Humidity'].std():.4f}% RH")
print(f"  Range: {df['Humidity'].min():.4f} to {df['Humidity'].max():.4f}% RH")
print(f"  Total change: {df['Humidity'].max() - df['Humidity'].min():.4f}% RH")
print(f"  Linear trend: {z[0]:.6f}% RH/s = {z[0]*60:.4f}% RH/min")

# Perform Shapiro-Wilk normality test
_, p_val = stats.shapiro(df['Humidity'])

print(f"\nShapiro-Wilk Normality Test (p > 0.05 = Gaussian):")
print(f"  Humidity: p = {p_val:.6f} {'✓ Gaussian' if p_val > 0.05 else '✗ NOT Gaussian'}")

plt.show()
