Quickstart
==========

This page provides a minimal installation check. Exact public method
signatures should be added after they have been verified against the released
Python bindings.

Check the import
----------------

.. code-block:: python

   import vector

   print(vector.Collection)
   print(vector.VectorRecord)
   print(vector.SearchResult)
   print(vector.Metric)

Top-level exports
-----------------

The v0.1.0 package exports:

* ``Collection``
* ``VectorRecord``
* ``SearchResult``
* ``Metric``
* ``import_csv``
* ``import_jsonl``
* ``import_npy``
* ``import_f32``

.. warning::

   Constructor arguments and method signatures are intentionally not guessed
   here. Add a full collection-and-search example after checking the binding
   implementation.
