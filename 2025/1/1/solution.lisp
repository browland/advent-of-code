(defvar *lines* '())
(defvar *zeroes* 0)
(defvar *pos* 50)

(defun rotate (start direction steps)
  (let ((newPos 0))
    (if (eq direction :cw)
        (setq newPos (mod (+ start steps) 100))
        (setq newPos (mod (- start steps) 100)))
    (if (eq newPos 0)
      (incf *zeroes*) t)
      newPos))

(with-open-file (infile "input.txt")
  (do ((line nil line)
       (done nil done)) ((eq done t) *lines*)
    (setq line (read-line infile nil))
    (if (eq line nil)
      (setq done t)
      (push line *lines*))))

(defvar *reversedLines* (reverse *lines*))

(defun extractParts (line)
  (list (subseq line 0 1) (subseq line 1))) 

(defvar *operationPairs*
  (mapcar #'extractParts *reversedLines*))

(dolist (pair *operationPairs* *zeroes*)
  (let ((direction (if (string= (car pair) "R") :cw :acw))
        (steps (parse-integer (car (cdr pair)))))
    (setq *pos* (rotate *pos* direction steps))))

(format t "solution: ~S~%" *zeroes*)