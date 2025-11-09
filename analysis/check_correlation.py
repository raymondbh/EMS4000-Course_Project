"""
Check correlation between temperature and humidity
"""

import pandas as pd
import numpy as np
from scipy import stats

# Load data
df = pd.read_csv('../data/sensor_data.csv')

# Calculate correlations
corr_bmp_hum = df['BMP_Temp'].corr(df['Humidity'])
corr_aht_hum = df['AHT_Temp'].corr(df['Humidity'])

print("="*60)
print("TEMPERATURE-HUMIDITY CORRELATION ANALYSIS")
print("="*60)

print(f"\nCorrelation between BMP280 Temperature and Humidity: {corr_bmp_hum:.4f}")
print(f"Correlation between AHT20 Temperature and Humidity:  {corr_aht_hum:.4f}")

if corr_bmp_hum < -0.5:
    print("\n✓ Strong NEGATIVE correlation confirmed!")
    print("  → As temperature decreases, relative humidity increases")
    print("  → This is physically expected for constant absolute humidity")
else:
    print("\n✗ Weak or no correlation")
    print("  → May indicate changing absolute humidity")

# Calculate expected RH change from temperature change
print("\n" + "="*60)
print("PHYSICAL INTERPRETATION")
print("="*60)

temp_change = df['BMP_Temp'].iloc[-1] - df['BMP_Temp'].iloc[0]
hum_change = df['Humidity'].iloc[-1] - df['Humidity'].iloc[0]

print(f"\nTemperature change: {temp_change:.3f}°C (cooling)")
print(f"Humidity change: {hum_change:.3f}% RH (rising)")
print(f"\nFor constant absolute humidity:")
print(f"  ~5-7% RH increase per 1°C cooling is typical")
print(f"  Expected RH change: ~{abs(temp_change)*6:.2f}% RH")
print(f"  Observed RH change: {hum_change:.2f}% RH")

if abs(hum_change) < abs(temp_change) * 6:
    print("\n✓ Observed humidity rise is LESS than expected")
    print("  → Suggests absolute humidity may also be changing")
    print("  → Room may be drying out slightly during measurement")
