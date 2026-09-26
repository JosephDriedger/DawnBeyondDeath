"""Clip registry: clip_table(character) -> {name: animkit.Clip}."""
import importlib

CHARACTERS = ["Auren", "Lurker", "Corrupt", "Soren"]


def clip_table(character):
    mod = importlib.import_module("clips_" + character.lower())
    return mod.build_table()
