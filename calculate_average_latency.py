import argparse

def main(args):
    with open(args.report_dir + "calotrigger_csynth.rpt") as fin:
        print(fin.readlines())
        
    return 0

if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("report_dir")
    print("\nFinished with exit code:", main(parser.parse_args()))