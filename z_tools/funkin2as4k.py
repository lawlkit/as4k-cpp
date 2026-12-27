# FUNKIN 2 AS4K
#### by lawlkit
# a tool to convert Funkin' charts to the format used by AS4K
# written with Psych charts in mind, but other chart formats may work...!

import json

def parse(p:str, starts_with_song_tag:bool):
    meta = ""
    chart = ""
    existing_notes = [""]
    print("beginning parsing process for file " + p)
    with open(p, "r") as f:
        print("parsing chart...")
        loaded = json.load(f)
        data = {}
        
        if starts_with_song_tag:
            data = loaded["song"]
        else:
            data = loaded

        for dict in data["notes"]:
            for note in dict["sectionNotes"]:
                note_to_add = str(note[0] / 1000.0) + "/" + str(note[1] % 4) + ";"

                if note_to_add in existing_notes:
                    print("duplicate note found! > note " + note_to_add + "\ndiscarding...")
                else:  
                    existing_notes.append(note_to_add)
                    chart += note_to_add

        print("parsing complete!")

    with open("chart.as4k", "w") as op:
        print("saving to output file...")
        op.write(chart)
        print("saved as chart.as4k in the working directory!")

    with open("as4k.meta", "w") as op:
        print("parsing meta...")
        meta = loaded["song"] + "\n" + str(loaded["bpm"])
        print("saving to output file...")
        op.write(meta)
        print("saved as as4k.meta in the working directory!")


filepath = input("enter the file path to the funkin' chart -> ")

parse(filepath, False) # TODO: make a functional detection system for checking for "song" tag (for KE charts)