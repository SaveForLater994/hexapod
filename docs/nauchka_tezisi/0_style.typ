#let thesis-template(
  title-header: "Научно-технические тезисы",
  chapter-name: "Глава"
) = {
  set page(
    paper: "a4",
    margin: (left: 3cm, right: 1.5cm, top: 2cm, bottom: 2cm),
    header: align(right)[#text(size: 9pt, fill: gray)[#title-header]],
    footer: [
      #line(length: 100%, stroke: 0.5pt + gray)
      // #grid(
      //   columns: (1fr, 1fr),
      //   text(size: 9pt, fill: gray)[#chapter-name],
      //   align(right, text(size: 9pt, fill: gray)[Страница #counter(page).display()])
      // )
    ]
  )

  set text(font: "Liberation Sans", size: 12pt, lang: "ru")
  set par(justify: true, leading: 0.8em, first-line-indent: 1.25cm)
  set heading(numbering: "1.1")
}
