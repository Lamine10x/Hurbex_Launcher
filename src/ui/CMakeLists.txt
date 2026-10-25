# Modèles de vue (MVVM) : un par écran. Ils exposent des données et des actions
# à RmlUi (data-model) et appellent les services. Aucune logique métier ici.
hurbex_module(hurbex_ui
    SOURCES Translator.cpp TranslatingSystemInterface.cpp HomeViewModel.cpp
    DEPS hurbex_core hurbex_library hurbex_launch hurbex_sessions RmlUi::RmlUi
    PRIVATE_DEPS yyjson::yyjson)
