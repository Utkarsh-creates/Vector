Installation
============

Supported environment
---------------------

The v0.1.0 wheel is built for Windows 10/11 (64-bit) and CPython 3.13
(64-bit). NumPy 1.24 or newer is a package dependency and is installed
automatically by pip.

Other operating systems and Python versions are not supported by this wheel.

Use a virtual environment
-------------------------

Install VECTOR in a dedicated virtual environment to isolate its dependencies
from your system Python installation and other projects.

Open Command Prompt in your project directory:

.. code-block:: bat

   py -3.13 -m venv .venv
   .venv\Scripts\activate
   python -m pip install --upgrade pip

Install the wheel
-----------------

Download ``vector_engine-0.1.0-cp313-cp313-win_amd64.whl`` from the
`GitHub Releases page <https://github.com/Utkarsh-creates/Vector/releases>`_.
From the directory containing the downloaded wheel, run:

.. code-block:: bat

   python -m pip install vector_engine-0.1.0-cp313-cp313-win_amd64.whl

Pip installs the declared NumPy dependency automatically if needed.

Verify the installation
-----------------------

.. code-block:: python

   import vector

   print(vector.Collection)
   print("VECTOR installed successfully!")

The wheel is precompiled. End users do not need MSVC, CMake, Ninja, or
pybind11 to install it.
