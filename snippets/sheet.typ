// Shared helpers for the prose sheets (.typ snippets); not a snippet.
#let sans = sys.inputs.at("sans", default: "Helvetica Neue")
// A theorem or technique: bold sans name, then the text.
#let t(name, body) = [#text(font: sans, weight: "bold", size: 6.5pt, name) #h(2pt) #body]
// A section row spanning both columns of a formula table.
#let sec(title) = table.cell(colspan: 2, inset: (top: 4pt, bottom: 1.5pt, x: 2pt),
  text(font: sans, weight: "bold", size: 6.3pt, tracking: 0.05em, upper(title)))
// A table of library functions: code on the left, what to know on the right.
#let lib(..cells) = table(columns: (auto, 1fr), stroke: none, inset: (x: 2pt, y: 1.4pt),
  fill: (_, y) => if calc.odd(y) { luma(238) }, ..cells)
