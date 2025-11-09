"""
Temperature time series analysis showing thermal drift
"""

import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
from scipy import stats

# Load data
df = pd.read_csv('../data/sensor_data.csv')

# Convert timestamp to seconds
time = df['Timestamp'] / 1000.0

# Create single plot with both temperatures
fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(10, 8))

# BMP280 Temperature
ax1.plot(time, df['BMP_Temp'], 'b-', alpha=0.7, linewidth=1.0, label='BMP280')
z1 = np.polyfit(time, df['BMP_Temp'], 1)
p1 = np.poly1d(z1)
ax1.plot(time, p1(time), "r--", alpha=0.8, linewidth=2, 
         label=f'Linear trend: {z1[0]*60:.4f}$^\circ$C/min')
ax1.set_ylabel('Temperature ($^\circ$C)', fontsize=11)
ax1.set_title('BMP280 Temperature over Time', fontsize=12, fontweight='bold')
ax1.grid(True, alpha=0.3)
ax1.legend(fontsize=10)

# AHT20 Temperature
ax2.plot(time, df['AHT_Temp'], 'g-', alpha=0.7, linewidth=1.0, label='AHT20')
z2 = np.polyfit(time, df['AHT_Temp'], 1)
p2 = np.poly1d(z2)
ax2.plot(time, p2(time), "r--", alpha=0.8, linewidth=2,
         label=f'Linear trend: {z2[0]*60:.4f}$^\circ$C/min')
ax2.set_xlabel('Time (s)', fontsize=11)
ax2.set_ylabel('Temperature ($^\circ$C)', fontsize=11)
ax2.set_title('AHT20 Temperature over Time', fontsize=12, fontweight='bold')
ax2.grid(True, alpha=0.3)
ax2.legend(fontsize=10)

plt.tight_layout()
plt.savefig('../report/figures/temperature_timeseries.png', dpi=300)
print("Saved: ../report/figures/temperature_timeseries.png")

# Print statistics
print("\n" + "="*60)
print("TEMPERATURE TREND ANALYSIS")
print("="*60)
print(f"\nBMP280 Temperature:")
print(f"  Mean: {df['BMP_Temp'].mean():.4f}°C")
print(f"  Std:  {df['BMP_Temp'].std():.4f}°C")
print(f"  Range: {df['BMP_Temp'].min():.4f} to {df['BMP_Temp'].max():.4f}°C")
print(f"  Total change: {df['BMP_Temp'].max() - df['BMP_Temp'].min():.4f}°C")
print(f"  Linear trend: {z1[0]:.6f}°C/s = {z1[0]*60:.4f}°C/min")

print(f"\nAHT20 Temperature:")
print(f"  Mean: {df['AHT_Temp'].mean():.4f}°C")
print(f"  Std:  {df['AHT_Temp'].std():.4f}°C")
print(f"  Range: {df['AHT_Temp'].min():.4f} to {df['AHT_Temp'].max():.4f}°C")
print(f"  Total change: {df['AHT_Temp'].max() - df['AHT_Temp'].min():.4f}°C")
print(f"  Linear trend: {z2[0]:.6f}°C/s = {z2[0]*60:.4f}°C/min")

# Perform Shapiro-Wilk normality test
_, p_bmp = stats.shapiro(df['BMP_Temp'])
_, p_aht = stats.shapiro(df['AHT_Temp'])

print(f"\nShapiro-Wilk Normality Test (p > 0.05 = Gaussian):")
print(f"  BMP280: p = {p_bmp:.6f} {'✓ Gaussian' if p_bmp > 0.05 else '✗ NOT Gaussian'}")
print(f"  AHT20:  p = {p_aht:.6f} {'✓ Gaussian' if p_aht > 0.05 else '✗ NOT Gaussian'}")

plt.show()
