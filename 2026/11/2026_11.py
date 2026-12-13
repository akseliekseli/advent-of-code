import csv
import argparse
import re
import numpy as np
import copy
from collections import defaultdict
import time
from scipy.optimize import fsolve


def func(x):
    file = "example.txt"
    lines = open(file, "r").read().splitlines()
    acc = x
    for line in lines:
        if len(line.split(" ")) > 5:
            line += " else acc"
        acc = eval(line[5:])
    return acc


class Solution:
    input_filename = "input.txt"
    input_filename_test = "example.txt"

    def __init__(self, test=False):
        self.file = (
            open(self.input_filename_test, "r").read()
            if test
            else open(self.input_filename, "r").read()
        )
        self.lines = self.file.splitlines()

    def silver(self):
        acc = 2026
        for ii, line in enumerate(self.lines):
            if len(line.split(" ")) > 5:
                line += " else acc"
            acc = eval(line[5:])
        return acc

    def gold(self, location_id):
        return 0


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--test", help="True/False")
    args = parser.parse_args()
    test = True if args.test in ["True", "true"] else False

    start = time.time()
    solution = Solution(test=test)
    silver = solution.silver()
    gold = solution.gold(silver)
    end = time.time()
    print(f"Results silver: {silver}")
    print(f"Results gold: {gold}")
    print(f"Runtime: {end - start}")
