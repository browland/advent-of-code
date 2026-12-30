#|
This is a weird implementation as it's written for a Lisp compiler/interpreter in its early stages.  So I need to work
around some limitations.
|#

(defvar *lines* '())

(with-open-file (infile "input.txt")
  (do ((line nil line) (done nil done))
    ((eq done t) *lines*)
    (setq line (read-line infile nil))
    (if (eq line nil) (setq done t) (push line *lines*))))

(defvar *reversedLines* (reverse *lines*))

(defvar *numbers* (mapcar #'parse-integer *reversedLines*))

; a-list for number to count of occurrences
(defvar *numberToCount* '())
(defvar loopCount 0)

;; Set up association list to hold each number to count of occurrences
(dolist (num *numbers* nil)
  (let ((entry (assoc num *numberToCount*)))
    (cond
      ((eq nil entry)
        (let ((newEntry (cons num 1)))
          (push newEntry *numberToCount*)))
      (t
        (let ((currCount (cdr entry)))
          (rplacd entry (+ currCount 1)))))))

;; have to declare as global as lambda captures don't get updated yet!
(defvar *highestEntry* nil)
(defvar *highestEntries* '())

(defun highestCountEntry ()
  (dolist (entry *numberToCount* nil)
    (cond
      ((eq entry (assoc (car entry) *highestEntries*))
        t)
      ((eq *highestEntry* nil)
        (setq *highestEntry* entry))
      ((> (cdr entry) (cdr *highestEntry*))
        (setq *highestEntry* entry))
      (t t))))

; Yes this approach is bad ... we need to add sorting and removal functions, but for now this works.

(highestCountEntry)
*highestEntry*
(push *highestEntry* *highestEntries*)
*highestEntries*

(setq *highestEntry* nil)

(highestCountEntry)
*highestEntry*
(push *highestEntry* *highestEntries*)
*highestEntries*

(setq *highestEntry* nil)

(highestCountEntry)
*highestEntry*
(push *highestEntry* *highestEntries*)
(format t "solution: ~S~%" *highestEntries*)

; Numbers with highest entries, with counts:
; (we also still need to implement multiply function - multiply the three keys below to get the solution)
; ((839 . 6) . ((133 . 6) . ((596 . 7) . nil)))
