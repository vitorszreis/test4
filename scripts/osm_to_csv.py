import xml.etree.ElementTree as ET
import csv
import sys

def osm_to_csv(input_file, output_file):
    tree = ET.parse(input_file)
    root = tree.getroot()

    with open(output_file, 'w', newline='', encoding='utf-8') as csvfile:
        writer = csv.writer(csvfile)
        writer.writerow(['longitude', 'latitude', 'name', 'category'])

        for node in root.findall('.//node'):
            lon = node.get('lon')
            lat = node.get('lat')
            name = ''
            category = ''

            for tag in node.findall('tag'):
                k = tag.get('k')
                v = tag.get('v')
                if k == 'name':
                    name = v
                elif k in ['amenity', 'shop', 'tourism', 'healthcare']:
                    category = v

            if name and category:  # Só exporta nós com nome e categoria válidos
                writer.writerow([lon, lat, name, category])

if __name__ == '__main__':
    if len(sys.argv) != 3:
        print("Uso: python osm_to_csv.py <input.osm> <output.csv>")
        sys.exit(1)
    osm_to_csv(sys.argv[1], sys.argv[2])