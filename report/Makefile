MAIN = report
TEX_SOURCES = Makefile \
              $(MAIN).tex \
				report.tex



all: $(MAIN).pdf

report.pdf: $(TEX_SOURCES)
	pdflatex $(MAIN)
	pdflatex $(MAIN)

clean:
	rm -f $(MAIN).pdf *.log *.aux *.out *.toc *.dvi