# EMS4000 Technical Report

## Build Instructions

### Requirements
- LaTeX distribution (TeX Live, MiKTeX, or similar)
- IEEEtran document class

### Compile
```bash
pdflatex EMS4000_Technical_Report.tex
bibtex EMS4000_Technical_Report
pdflatex EMS4000_Technical_Report.tex
pdflatex EMS4000_Technical_Report.tex
```

Or use latexmk for automatic compilation:
```bash
latexmk -pdf EMS4000_Technical_Report.tex
```

### Online Alternative
Upload `EMS4000_Technical_Report.tex` to [Overleaf](https://www.overleaf.com) for online compilation.

## Customization

### Personal Information
Update the following in the LaTeX file:
- Line 28: Replace `[Etternavn]` with your last name
- Line 29-32: Fill in institution, university, city, and email

### Figures
The report references figures in the `figures/` subdirectory:
- `pressure_timeseries.png` (already generated)
- `humidity_timeseries.png` (already generated)
- Additional histograms (already generated)

You can add more figures by placing them in `report/figures/` and referencing with:
```latex
\includegraphics[width=0.48\textwidth]{figures/your_figure.png}
```

### References
Replace the placeholder in the bibliography section with actual references:
- Datasheets (BMP280, AHT20, STM32F401RE)
- Zephyr documentation
- Academic papers on MEMS sensors
- I2C protocol specifications

Example:
```latex
\bibitem{bmp280}
Bosch Sensortec, "BMP280 Digital Pressure Sensor Datasheet," 
BST-BMP280-DS001-19, Rev. 1.19, Jan. 2018.

\bibitem{aht20}
Aosong Electronics, "AHT20 Integrated Temperature and Humidity Sensor," 
2020.

\bibitem{zephyr}
Zephyr Project, "Zephyr Project Documentation," 
\url{https://docs.zephyrproject.org}, 2025.
```

## Structure

The report follows IEEE conference format with sections:
1. **Abstract** - Summary of the project
2. **Introduction** - Objectives and requirements
3. **Hardware Architecture** - MCU and sensors
4. **Software Architecture** - Implementation details
5. **Data Collection and Analysis** - Results
6. **Results and Discussion** - Findings and challenges
7. **Conclusions** - Summary and future work
8. **Acknowledgments** - Credits
9. **References** - Citations

## Notes

- All measurements and statistics are already filled in from your actual data
- Code listings use the `lstlisting` environment
- Tables use `booktabs` for professional appearance
- The document compiles to approximately 6-8 pages in IEEE two-column format
