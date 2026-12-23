# Generates the built-in cover image catalog from coverimages.md.
#
# Inputs:  COVER_IMAGES_MD        path to coverimages.md
#          COVER_THUMBNAIL_DIR    directory with <preview name>.png thumbnails
# Outputs: ${CMAKE_CURRENT_BINARY_DIR}/CoverImageCatalog.inc  (C++ initializer list)
#          ${CMAKE_CURRENT_BINARY_DIR}/CoverThumbnails.qrc    (thumbnail resources)
#
# coverimages.md format: "## Category" headings, then per image one
# <img src=".../CoverImages/name.png"> followed by one or more
# <a href="URL">WIDTHxHEIGHT</a> download links.

set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${COVER_IMAGES_MD}")

file(STRINGS "${COVER_IMAGES_MD}" cover_md_lines ENCODING UTF-8)

set(catalog_entries "")
set(qrc_files "")
set(category "")
set(entry_open FALSE)
set(entry_count 0)

macro(close_entry)
    if(entry_open)
        string(APPEND catalog_entries "    } },\n")
        set(entry_open FALSE)
    endif()
endmacro()

foreach(line IN LISTS cover_md_lines)
    if(line MATCHES "^##[ \t]+(.+)$")
        close_entry()
        string(STRIP "${CMAKE_MATCH_1}" category)
    elseif(line MATCHES "<img src=\"[^\"]*/([^\"/]+)\\.png\"")
        close_entry()
        set(preview "${CMAKE_MATCH_1}")
        set(thumbnail "")
        if(EXISTS "${COVER_THUMBNAIL_DIR}/${preview}.png")
            set(thumbnail ":/covers/${preview}.png")
            string(APPEND qrc_files "        <file alias=\"covers/${preview}.png\">${COVER_THUMBNAIL_DIR}/${preview}.png</file>\n")
        else()
            message(WARNING "No thumbnail for cover image '${preview}'. Run tools/make_cover_thumbnails.py.")
        endif()
        string(APPEND catalog_entries "    { \"${category}\", \"${preview}\", \"${thumbnail}\", {\n")
        set(entry_open TRUE)
        math(EXPR entry_count "${entry_count} + 1")
    elseif(entry_open AND line MATCHES "<a href=\"([^\"]+)\">([^<]+)</a>")
        string(APPEND catalog_entries "        { \"${CMAKE_MATCH_2}\", \"${CMAKE_MATCH_1}\" },\n")
    endif()
endforeach()
close_entry()

if(entry_count EQUAL 0)
    message(FATAL_ERROR "No cover images found in ${COVER_IMAGES_MD}")
endif()
message(STATUS "Cover image catalog: ${entry_count} images")

# Only touch outputs when their content changes, so rebuilds stay incremental
function(write_if_changed path content)
    file(WRITE "${path}.tmp" "${content}")
    configure_file("${path}.tmp" "${path}" COPYONLY)
    file(REMOVE "${path}.tmp")
endfunction()

write_if_changed("${CMAKE_CURRENT_BINARY_DIR}/CoverImageCatalog.inc"
    "// Generated from coverimages.md by CoverImageCatalog.cmake. Do not edit.\n${catalog_entries}")
write_if_changed("${CMAKE_CURRENT_BINARY_DIR}/CoverThumbnails.qrc"
    "<!DOCTYPE RCC>\n<RCC version=\"1.0\">\n    <qresource prefix=\"/\">\n${qrc_files}    </qresource>\n</RCC>\n")
