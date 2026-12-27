# QUAVER 2 AS4K
#### by lawlkit
# a tool to convert QUAVER charts to the format used by AS4K

def get_direct_value(src:str, infostr:str) -> str:
    string = src
    string = string.replace(infostr, "")
    string = string.replace("\n", "")
    return string

def parse(p:str):
    print(p)
    meta_tmp = ["", ""]
    chart = ""
    qua_lines = open(p, "r").readlines()
    existing_notes = [""] # this should literally not happen ever

    print("beginning parsing process for file " + p)

    for i in range(len(qua_lines)):
        line = qua_lines[i]

        if line.startswith("Title"):
            meta_tmp[0] = get_direct_value(line, "Title: ")
        
        if line.startswith("- Bpm"):
            meta_tmp[1] = get_direct_value(line, "- Bpm: ")

        if line.startswith("- StartTime: "):
            timingstr = get_direct_value(line, "- StartTime: ")
            timingstr = str(float(timingstr) / 1000.0)           
            lanestr = get_direct_value(qua_lines[i+1], "  Lane: ")
            lanestr = str(int(lanestr) - 1)

            notestr = timingstr + "/" + lanestr + ";"
            if notestr in existing_notes:
                print("duplicate note found! > note " + notestr + "\ndiscarding...")
            else:  
                existing_notes.append(notestr)
                chart += notestr
   
    with open("as4k.meta", "w") as op:
        print("meta parsing complete! saved to as4k.meta in the working directory!")
        op.write(meta_tmp[0] + "\n" + meta_tmp[1])
    with open("chart.as4k", "w") as op:
        print("saving chart to output file...")
        op.write(chart)
        print("saved as chart.as4k in the working directory!")

filepath = input("enter the file path to the quaver chart (.qua) -> ")

parse(filepath)