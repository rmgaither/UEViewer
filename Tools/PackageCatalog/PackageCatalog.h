#include "Core.h"
#include "UnCore.h"
#include "UnrealPackage/UnPackage.h"
#include "UnrealPackage/PackageUtils.h"
#include "UnObject.h"

#include <stdio.h>

// Export CSV with columns:
// PackageRelativePath,PackageFilename,ObjectIndex,ObjectName,ClassName,SerialSize
void ExportLoadedPackagesCatalogCSV()
{
	// Optional progress dialog only when UI is present
#if HAS_UI
	UIProgressDialog progress;
	progress.Show("Export package catalog");
	progress.SetDescription("Exporting packages...");
#endif

	FStaticString<MAX_PACKAGE_PATH> OutFile;
	appSprintf(ARRAY_ARG(OutFile), "PackageCatalog.csv");
	FILE* f = fopen(*OutFile, "wb");
	if (!f)
	{
		appPrintf("Unable to create %s\n", *OutFile);
#if HAS_UI
		progress.CloseDialog();
#endif
		return;
	}

	// CSV header
	fprintf(f, "PackageRelativePath,PackageFilename,ObjectIndex,ObjectName,ClassName,SerialSize\n");

	// Iterate fully loaded packages
	for (int p = 0; p < GFullyLoadedPackages.Num(); p++)
	{
		UnPackage* pkg = GFullyLoadedPackages[p];
		if (!pkg) continue;

		// Get package relative path (if available via FileInfo), otherwise use GetFilename()
		FStaticString<MAX_PACKAGE_PATH> RelPath;
		if (pkg->FileInfo)
			pkg->FileInfo->GetRelativeName(RelPath);
		else
			appSprintf(ARRAY_ARG(RelPath), "%s", *pkg->GetFilename());

		const char* pkgFilename = *pkg->GetFilename();

		for (int idx = 0; idx < pkg->Summary.ExportCount; idx++)
		{
			const FObjectExport& Exp = pkg->ExportTable[idx];
			// full object path (outer.object style)
			char fullExportName[2048];
			pkg->GetFullExportName(Exp, fullExportName, ARRAY_COUNT(fullExportName));
			// class name
			const char* className = pkg->GetClassNameFor(Exp);
			// object name (FName -> const char*)
			const char* objName = *Exp.ObjectName;
			// serial size
			int serialSize = Exp.SerialSize;

			// Write CSV row (quote fields to be safe)
			fprintf(f, "\"%s\",\"%s\",%d,\"%s\",\"%s\",%d\n",
				*RelPath, pkgFilename, idx, objName ? objName : "", className ? className : "", serialSize);
		}
	}

	fclose(f);

	appPrintf("Package catalog written to %s\n", *OutFile);

#if HAS_UI
	progress.CloseDialog();
#endif
}#pragma once

// Export CSV for packages currently loaded into memory (GFullyLoadedPackages)
void ExportLoadedPackagesCatalogCSV();#pragma once

// Export CSV for packages currently loaded into memory (GFullyLoadedPackages)
void ExportLoadedPackagesCatalogCSV();