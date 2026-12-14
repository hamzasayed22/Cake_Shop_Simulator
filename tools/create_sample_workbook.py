"""Create a dependency-free Excel workbook with deterministic expected-value results."""
from pathlib import Path
from zipfile import ZIP_DEFLATED, ZipFile
from xml.sax.saxutils import escape

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "data" / "sample-results.xlsx"
probs = [0.05, 0.10, 0.05, 0.10, 0.15, 0.30, 0.15, 0.05, 0.05]
demands = list(range(9))
price, cost, salvage = 8.5, 5.0, 2.5
rows = []
for qty in range(max(demands) + 1):
    expected = sum(p * (price * min(qty, d) + salvage * max(qty-d, 0) - cost*qty)
                   for d, p in zip(demands, probs))
    rows.append((qty, expected))
best = max(rows, key=lambda row: row[1])

def col(n):
    s = ""
    while n:
        n, rem = divmod(n-1, 26)
        s = chr(65+rem) + s
    return s

def sheet_xml(data):
    row_xml = []
    for ri, row in enumerate(data, 1):
        cells = []
        for ci, value in enumerate(row, 1):
            ref = f"{col(ci)}{ri}"
            if isinstance(value, (int, float)):
                cells.append(f'<c r="{ref}"><v>{value}</v></c>')
            else:
                cells.append(f'<c r="{ref}" t="inlineStr"><is><t>{escape(str(value))}</t></is></c>')
        row_xml.append(f'<row r="{ri}">{"".join(cells)}</row>')
    return ('<?xml version="1.0" encoding="UTF-8" standalone="yes"?>'
            '<worksheet xmlns="http://schemas.openxmlformats.org/spreadsheetml/2006/main">'
            f'<sheetData>{"".join(row_xml)}</sheetData></worksheet>')

summary = [
    ["Cake Shop Simulation — deterministic expected value"],
    ["Selling price ($)", price], ["Unit cost ($)", cost], ["Salvage value ($)", salvage],
    ["Demand model", "Discrete demand 0–8 from supplied CDF"],
    ["Recommended quantity (cakes/day)", best[0]],
    ["Expected daily profit ($)", best[1]],
    ["Profit formula", "price × sold + salvage × leftover − unit cost × quantity"],
    ["Note", "Expected values are exact for the supplied demand probabilities; browser results use simulation trials."],
]
results = [["Quantity (cakes)", "Expected daily profit ($)"]] + [[x, round(y, 6)] for x, y in rows]
demand = [["Demand (cakes)", "Probability"]] + [[d, p] for d, p in zip(demands, probs)]

types = ('<?xml version="1.0" encoding="UTF-8" standalone="yes"?>'
         '<Types xmlns="http://schemas.openxmlformats.org/package/2006/content-types">'
         '<Default Extension="rels" ContentType="application/vnd.openxmlformats-package.relationships+xml"/>'
         '<Default Extension="xml" ContentType="application/xml"/>'
         '<Override PartName="/xl/workbook.xml" ContentType="application/vnd.openxmlformats-officedocument.spreadsheetml.sheet.main+xml"/>'
         + ''.join(f'<Override PartName="/xl/worksheets/sheet{i}.xml" ContentType="application/vnd.openxmlformats-officedocument.spreadsheetml.worksheet+xml"/>' for i in range(1,4))
         + '</Types>')
workbook = ('<?xml version="1.0" encoding="UTF-8" standalone="yes"?>'
            '<workbook xmlns="http://schemas.openxmlformats.org/spreadsheetml/2006/main" xmlns:r="http://schemas.openxmlformats.org/officeDocument/2006/relationships">'
            '<sheets><sheet name="Summary" sheetId="1" r:id="rId1"/><sheet name="Quantity Results" sheetId="2" r:id="rId2"/><sheet name="Demand Distribution" sheetId="3" r:id="rId3"/></sheets></workbook>')
rels = ('<?xml version="1.0" encoding="UTF-8" standalone="yes"?>'
        '<Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships">'
        '<Relationship Id="rId1" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/worksheet" Target="worksheets/sheet1.xml"/>'
        '<Relationship Id="rId2" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/worksheet" Target="worksheets/sheet2.xml"/>'
        '<Relationship Id="rId3" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/worksheet" Target="worksheets/sheet3.xml"/></Relationships>')
root_rels = ('<?xml version="1.0" encoding="UTF-8" standalone="yes"?>'
             '<Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships">'
             '<Relationship Id="rId1" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/officeDocument" Target="xl/workbook.xml"/></Relationships>')
with ZipFile(OUT, "w", ZIP_DEFLATED) as z:
    z.writestr("[Content_Types].xml", types)
    z.writestr("_rels/.rels", root_rels)
    z.writestr("xl/workbook.xml", workbook)
    z.writestr("xl/_rels/workbook.xml.rels", rels)
    for i, rows_data in enumerate((summary, results, demand), 1):
        z.writestr(f"xl/worksheets/sheet{i}.xml", sheet_xml(rows_data))
print(f"Created {OUT}")
