print(
    [
        eval(line[5:] + " else acc") if len(line.split(" ")) > 5 else eval(line[5:])
        for line in open("input.txt", "r").read().splitlines()
    ]
)
