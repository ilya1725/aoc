
# Get the ProjectBits code
set(project "projectbits")
set(FETCHCONTENT_QUIET OFF)
FetchContent_Declare(
    ${project}
    GIT_REPOSITORY "https://github.com/ilya1725/ProjectBits"
    GIT_TAG        528453581990252983e94856296a842c5aaceb9d
    GIT_PROGRESS   true
    SOURCE_SUBDIR  none   # headers only; skip ProjectBits' own CMake build
)
FetchContent_MakeAvailable(${project})
set(PROJECTBITS_PATH "${${project}_SOURCE_DIR}" CACHE INTERNAL "ProjectBits path")
