#import "../stp_typst_template_for_everyday_use/lib/stp2024.typ"

#show: stp2024.template

// Титульный лист
#include "011_titulnik_melchanka.typ"

#pagebreak()
// Содержание с 4-й страницы
#counter(page).update(4)
#stp2024.full_outline()

// Введение
#include "020_introduction.typ"


#include "030_architectura_vichislitelnoi_systemi.typ"
#include "040_platforma_programmnogo_obespechenia.typ"
#include "050_teoriticheskoye_obosnovaniye.typ"

//До 4-5 пунктов все готово


#include "051_proektirovanie_melchanka.typ"
#include "chapters/walking/walking_proect.typ"
#include "061_architectura_melchanka.typ"
#include "chapters/walking/walking_arch.typ"

#pagebreak()
// Заключение
#include "070_conclusion.typ"

#pagebreak()



#bibliography(("bibliography.bib", "bibliography_walking.bib", "bibliography_web_ui.bib"))

#include "080_additions.typ"
