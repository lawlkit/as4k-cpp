# FUNKIN 2 AS4K
#### by lawlkit
# a tool to convert Funkin' charts to the format used by AS4K
# written with Psych charts in mind, but other chart formats may work...!

import json

def parse(p:str):
    final = ""
    print("beginning parsing process for file " + p)
    with open(p, "r") as f:
        print("parsing file...")
        loaded = json.load(f)
        data = {}
        
        if "song" in loaded and loaded["song"] is not str:
            data = loaded["song"]
        else:
            data = loaded

        for dict in data["notes"]:
            for note in dict["sectionNotes"]:
                final += str(note[0] / 1000.0) + "/" + str(note[1] % 4) + ";"

        print("parsing complete!")

    with open("chart.as4k", "w") as op:
        print("saving to output file...")
        op.write(final)
        print("saved as chart.as4k in the working directory!")


filepath = input("enter the file path to the funkin' chart -> ")

parse(filepath)