"""Mini BI pipeline: CSV extract, transform, SQL analysis and CSV report.
Run: python sales_bi.py > monthly_report.csv
Uses only the Python standard library and illustrative sample data.
"""
import csv
import io
import sqlite3
import sys

SALES = """date,category,units,unit_price,unit_cost
2026-01-05,Sensors,12,18,10
2026-01-17,Boards,5,32,20
2026-02-03,Sensors,15,18,10
2026-02-21,Boards,8,32,20
2026-03-06,Sensors,11,18,10
2026-03-19,Boards,10,32,20
"""


def main():
    rows = csv.DictReader(io.StringIO(SALES))
    with sqlite3.connect(":memory:") as db:
        db.execute("CREATE TABLE sales (day TEXT, category TEXT, units INTEGER, price REAL, cost REAL)")
        db.executemany("INSERT INTO sales VALUES (?, ?, ?, ?, ?)", (
            (r["date"], r["category"], int(r["units"]),
             float(r["unit_price"]), float(r["unit_cost"])) for r in rows
        ))
        report = db.execute("""
            SELECT substr(day, 1, 7) AS month, category, SUM(units),
                   ROUND(SUM(units * price), 2),
                   ROUND(SUM(units * (price - cost)), 2)
            FROM sales GROUP BY month, category ORDER BY month, category
        """)
        writer = csv.writer(sys.stdout)
        writer.writerow(["month", "category", "units", "revenue", "gross_margin"])
        writer.writerows(report)


if __name__ == "__main__":
    main()
