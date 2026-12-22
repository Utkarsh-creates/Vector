from datetime import date
from pathlib import Path

project = "VECTOR"
author = "VECTOR contributors"
copyright = f"{date.today().year}, {author}"
release = "0.1.0"
version = release

extensions = [
    "sphinx.ext.autodoc",
    "sphinx.ext.napoleon",
    "sphinx.ext.intersphinx",
    "sphinx_copybutton",
]
templates_path = ["_templates"]
exclude_patterns = ["_build", "Thumbs.db", ".DS_Store"]
root_doc = "index"
source_suffix = {".rst": "restructuredtext"}

html_theme = "sphinx_rtd_theme"
html_title = "VECTOR Documentation"
html_short_title = "VECTOR"
html_static_path = ["_static"]
logo = Path(__file__).resolve().parents[1] / "docs" / "vector-logo-light.svg"
if logo.exists():
    html_logo = str(logo)

html_theme_options = {
    "navigation_depth": 4,
    "collapse_navigation": False,
    "sticky_navigation": True,
    "titles_only": False,
    "prev_next_buttons_location": "both",
    "style_external_links": True,
}
html_context = {
    "display_github": True,
    "github_user": "Utkarsh-creates",
    "github_repo": "Vector",
    "github_version": "main",
    "conf_py_path": "/documentation/",
}
html_baseurl = "https://utkarsh-creates.github.io/Vector/"
intersphinx_mapping = {"python": ("https://docs.python.org/3", None)}
autodoc_typehints = "description"
autodoc_member_order = "bysource"
napoleon_google_docstring = True
napoleon_numpy_docstring = True
